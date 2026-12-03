#include "new_thread0.h"
#include <stdlib.h>

#define TEST_TASK_STACK_SIZE        (256)

/* Values range from 0 through configMAX_PRIORITIES-1,
 * where a value of 0 represents the lowest priority. */
#define TEST_TASK_PRIORITY_LOWER    (0U)

/* Variables used. */
fsp_err_t    err              = FSP_SUCCESS;
uint32_t     start            = 0U;
uint32_t     end              = 0U;
volatile int g_task_0_counter = 0;
volatile int g_task_1_counter = 0;
int          Delta            = 0;
TaskHandle_t g_task0_handle   = NULL;
TaskHandle_t g_task1_handle   = NULL;
StaticTask_t g_task0_ctrl;
StaticTask_t g_task1_ctrl;

/* For (__CCRH__) compiler.
 * Apply 8-byte alignment with CC-RH format (StackType_t). */
typedef union
{
    uint64_t    align_dummy;
    StackType_t stack[TEST_TASK_STACK_SIZE];
} AlignedStack_Type1;

static AlignedStack_Type1 g_task_0_stack;
static AlignedStack_Type1 g_task_1_stack;

void task_0_entry(void * pvParameters);
void task_1_entry(void * pvParameters);

/* Task 0. Counting the variable g_task_0_counter. */
void task_0_entry (void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
    while (1)
    {
        g_task_0_counter++;
    }
}

/* Task 1. Counting the variable g_task_1_counter. */
void task_1_entry (void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
    while (1)
    {
        g_task_1_counter++;
    }
}

/* New Thread entry function */
/* pvParameters contains TaskHandle_t */
void new_thread0_entry (void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    /* Example 1 - Timer Expiration:
     * The FreeRTOS port shall support time delays using SysTick.
     * Delay for 50 ticks. If this returns, delays are working. */

    /* Handle any errors. This function should be defined by the user. */
    assert(0U == start);
    assert(0U == end);

    /* Sleep for 50 ticks. When this returns, it shows that timer expiration is working correctly. */
    start = xTaskGetTickCount();
    vTaskDelay(50U);
    end = xTaskGetTickCount();

    /* Verify the system timer has increased. */
    assert(end > start);
    assert((49U <= (end - start)) && (51U >= (end - start)));

    /* Example 2 - Time Slicing:
     * Set up two tasks at the same priority. Each task increments a counter in a loop.
     * Run them for 1 second. Verify the counter values are within 33.33 percent of each other. */

    /* Checking the variable. */
    assert(0U == g_task_0_counter);
    assert(0U == g_task_1_counter);

    /* Create two tasks with priorities below the main test task. */
    g_task0_handle = xTaskCreateStatic(task_0_entry,
                                       "task 0",
                                       TEST_TASK_STACK_SIZE,
                                       (void *) 1,
                                       TEST_TASK_PRIORITY_LOWER,
                                       (StackType_t *) g_task_0_stack.stack,
                                       &g_task0_ctrl);
    assert(NULL != g_task0_handle);

    g_task1_handle = xTaskCreateStatic(task_1_entry,
                                       "task 1",
                                       TEST_TASK_STACK_SIZE,
                                       (void *) 1,
                                       TEST_TASK_PRIORITY_LOWER,
                                       (StackType_t *) g_task_1_stack.stack,
                                       &g_task1_ctrl);
    assert(NULL != g_task1_handle);

    /* Run the test for 1 second. */
    vTaskDelay(configTICK_RATE_HZ);

    /* Clean up. */
    vTaskDelete(g_task0_handle);
    vTaskDelete(g_task1_handle);

    /* The task 0 counter should be within 33.33% of the task 1 counter. */
    /* NOTE: Apply a 3% tolerance. */
    assert(0 == Delta);
    Delta = abs(g_task_0_counter - g_task_1_counter);
    assert((g_task_0_counter / 3) >= Delta);

    while (1)
    {
        vTaskDelay(1);
    }
}
