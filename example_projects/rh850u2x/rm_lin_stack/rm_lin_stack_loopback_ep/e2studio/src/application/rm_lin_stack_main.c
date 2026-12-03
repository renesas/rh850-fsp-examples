#include "application/rm_lin_stack_main.h"
#include "rm_lin_stack.h"
#include "rm_lin_stack_api.h"
#include "r_rlin3_lin.h"
#include "r_lin_api.h"
#include <string.h>
#include "bsp_api.h"
#include "common_data.h"
#include "r_ioport_api.h"
#include "r_ioport.h"
#include "hal_data.h"
#include <assert.h>

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* OSTM timer period in milliseconds,note must match the LIN Stack time base (1 ms) */
#define RM_LIN_STACK_INTERVAL_TIMER           (1U)

/* number of schedule in table */
#define LIN_STACK_TEST_MASTER_NUM_SCHEDULE    (4U)

/* number of schedule in table */
#define LIN_STACK_TEST_SLAVE_NUM_SCHEDULE     (1U)

/***********************************************************************************************************************
 * Function Name: calculate_timeout
 * Description  : Calculate the total timeout of all frames in a schedule table.
 **********************************************************************************************************************/
static inline uint32_t calculate_timeout (lin_stack_schedule_table_t const * p_schedule)
{
    uint32_t timeout = 0U;

    for (uint8_t i = 0U; i < p_schedule->num_frames; i++)
    {
        timeout += p_schedule->p_frame_info[i].timeout_slot;
    }

    return timeout;
}

/* Master frame data buffers */
uint8_t g_lin_master_frame1[8]      = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
uint8_t g_lin_master_frame2[8]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_master_frame3[8]      = {0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
uint8_t g_lin_master_frame4[8]      = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
uint8_t g_lin_master_frame5[8]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_master_frame6[8]      = {0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
uint8_t g_lin_master_frame7[8]      = {0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
uint8_t g_lin_master_frame_diag1[6] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
uint8_t g_lin_master_frame_diag2[RM_LIN_STACK_PDU_MAX];
uint8_t g_lin_master_frame_diag3[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_master_frame_diag4[RM_LIN_STACK_PDU_MAX];

/* Slave frame data buffers */
uint8_t g_lin_slave_frame1[8]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_slave_frame2[8]      = {0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
uint8_t g_lin_slave_frame3[8]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_slave_frame4[8]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_slave_frame5[8]      = {0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
uint8_t g_lin_slave_frame6[8]      = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_slave_frame_diag1[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t g_lin_slave_frame_diag2[RM_LIN_STACK_PDU_MAX];
uint8_t g_lin_slave_frame_diag3[6] = {0x01, 0x01, 0x01, 0x01, 0x01, 0x01};
uint8_t g_lin_slave_frame_diag4[RM_LIN_STACK_PDU_MAX];

/* Frame table for the master NORMAL schedule */
lin_stack_frame_info_t g_lin_stack_master_tbl_frames[] =
{
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 50,
        {0x24,                 {g_lin_master_frame1},   8,  LIN_CHECKSUM_TYPE_ENHANCED    }},
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_SUB, 60,
        {0x25,                 {g_lin_master_frame2},   8,  LIN_CHECKSUM_TYPE_ENHANCED    }},
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 70,
        {0x26,                 {g_lin_master_frame3},   8,  LIN_CHECKSUM_TYPE_ENHANCED    }},
};

/* Frame table for the master FLEX schedule */
lin_stack_frame_info_t g_lin_stack_master_tbl_frames1[] =
{
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 80,
        {0x27,                 {g_lin_master_frame4},   8,  LIN_CHECKSUM_TYPE_ENHANCED     }, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_SUB, 90,
        {0x28,                 {g_lin_master_frame5},   8,  LIN_CHECKSUM_TYPE_ENHANCED     }, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 100,
        {0x29,                 {g_lin_master_frame6},   8,  LIN_CHECKSUM_TYPE_ENHANCED     }, },
};

/* Frame table for the master DIAG schedule */
lin_stack_frame_info_t g_lin_stack_master_tbl_frame_diag[] =
{
    {LIN_STACK_FRAME_DIAG, LIN_STACK_FRAME_DIR_PUB, 50,
        {0x3C,                 {g_lin_master_frame_diag2},20, LIN_CHECKSUM_TYPE_CLASSIC}, },
    {LIN_STACK_FRAME_DIAG, LIN_STACK_FRAME_DIR_SUB, 50,
        {0x3D,                 {g_lin_master_frame_diag4},20, LIN_CHECKSUM_TYPE_CLASSIC}, },
};

/* Frame table for the slave (responds to all schedules) */
lin_stack_frame_info_t g_lin_stack_slave_tbl_frames[] =
{
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 0,
        {0x25,                 {g_lin_slave_frame2},    8,
        LIN_CHECKSUM_TYPE_ENHANCED}, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_SUB, 0,
        {0x26,                 {g_lin_slave_frame3},    8,
        LIN_CHECKSUM_TYPE_ENHANCED}, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_SUB, 0,
        {0x24,                 {g_lin_slave_frame1},    8,
        LIN_CHECKSUM_TYPE_ENHANCED}, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 0,
        {0x28,                 {g_lin_slave_frame5},    8,
        LIN_CHECKSUM_TYPE_ENHANCED}, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_SUB, 0,
        {0x29,                 {g_lin_slave_frame6},    8,
        LIN_CHECKSUM_TYPE_ENHANCED}, },
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_SUB, 0,
        {0x27,                 {g_lin_slave_frame4},    8,
        LIN_CHECKSUM_TYPE_ENHANCED}, },
    {LIN_STACK_FRAME_DIAG, LIN_STACK_FRAME_DIR_SUB, 0,
        {0x3C,                 {g_lin_slave_frame_diag2},RM_LIN_STACK_PDU_MAX,
        LIN_CHECKSUM_TYPE_CLASSIC}, },
    {LIN_STACK_FRAME_DIAG, LIN_STACK_FRAME_DIR_PUB, 0,
        {0x3D,                 {g_lin_slave_frame_diag4},20,
        LIN_CHECKSUM_TYPE_CLASSIC}, },
};

uint8_t g_lin_master_frame_null[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/* Frame table for the master NULL schedule (no frame is transferred) */
lin_stack_frame_info_t g_lin_stack_master_tbl_frame_null[] =
{
    {LIN_STACK_FRAME_UNCD, LIN_STACK_FRAME_DIR_PUB, 0,
        {0x00,                 {g_lin_master_frame_null},8, LIN_CHECKSUM_TYPE_ENHANCED}, },
};

/* Master schedule table (index matches lin_schedule_id_t) */
lin_stack_schedule_table_t g_lin_stack_master_sch_tbl[LIN_STACK_TEST_MASTER_NUM_SCHEDULE] =
{
    {LIN_STACK_SCHEDULE_NULL,   0,   g_lin_stack_master_tbl_frame_null  },
    {LIN_STACK_SCHEDULE_NORMAL, 3,   g_lin_stack_master_tbl_frames      },
    {LIN_STACK_SCHEDULE_NORMAL, 3,   g_lin_stack_master_tbl_frames1     },
    {LIN_STACK_SCHEDULE_DIAG,   2,   g_lin_stack_master_tbl_frame_diag  },
};

/* Slave schedule table */
lin_stack_schedule_table_t g_lin_stack_slave_sch_tbl[LIN_STACK_TEST_SLAVE_NUM_SCHEDULE] =
{
    {LIN_STACK_SCHEDULE_NORMAL, 8, g_lin_stack_slave_tbl_frames},
};

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/* Callback data */
volatile uint32_t g_timer_callback_count                 = 0U;
volatile uint32_t g_lin_stack_test_master_callback_count = 0U;
volatile uint32_t g_lin_stack_test_slave_callback_count  = 0U;
volatile lin_stack_callback_args_t g_lin_stack_test_master_cb_args;
volatile lin_stack_callback_args_t g_lin_stack_test_slave_cb_args;

/* Identifiers list array referenced by the slave configuration ("list_arr" in the FSP configuration).
 * The "_rom" suffix is appended by the code generator, so this name must not be changed. */
const uint8_t list_arr_rom[8] = {0x25, 0xA6, 0x64, 0xA8, 0xE9, 0xE7, 0x3C, 0x7D};

/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/
void lin_stack_example_open(void);
void lin_stack_example_prepare_schedule(void);
void lin_stack_example_close(void);
void clear_flag_event_interrupt(void);

/*******************************************************************************************************************//**
 * @brief Slave callback function for testing.
 * @param[in] p_args Callback arguments
 ***********************************************************************************************************************/
void lin_stack_test_callback_slave (lin_stack_callback_args_t * p_args)
{
    g_lin_stack_test_slave_cb_args = *p_args;
    g_lin_stack_test_slave_callback_count++;
}

/*******************************************************************************************************************//**
 * @brief Master callback function for testing.
 * @param[in] p_args Callback arguments
 ***********************************************************************************************************************/
void lin_stack_test_callback_master (lin_stack_callback_args_t * p_args)
{
    g_lin_stack_test_master_cb_args = *p_args;
    g_lin_stack_test_master_callback_count++;
}

/***********************************************************************************************************************
 * Function Name: lin_stack_example_open
 * Description  : Open LIN Stack Master and Slave.
 **********************************************************************************************************************/
void lin_stack_example_open (void)
{
    fsp_err_t err;

    /* Open LIN Stack Master. */
    err = RM_LIN_STACK_Open(&g_lin_stack0_ctrl, &g_lin_stack0_cfg);
    assert(FSP_SUCCESS == err);

    /* Open LIN Stack Slave. */
    err = RM_LIN_STACK_Open(&g_lin_stack1_ctrl, &g_lin_stack1_cfg);
    assert(FSP_SUCCESS == err);
}

/***********************************************************************************************************************
 * Function Name: lin_stack_example_prepare_schedule
 * Description  : Prepare schedule transport layer communication.
 **********************************************************************************************************************/
void lin_stack_example_prepare_schedule (void)
{
    fsp_err_t err;

    /* Assign schedule table to Master. */
    err = RM_LIN_STACK_ScheduleTableAssign(&g_lin_stack0_ctrl,
                                           g_lin_stack_master_sch_tbl,
                                           LIN_STACK_TEST_MASTER_NUM_SCHEDULE);

    assert(FSP_SUCCESS == err);

    /* Assign schedule table to Slave. */
    err = RM_LIN_STACK_ScheduleTableAssign(&g_lin_stack1_ctrl,
                                           g_lin_stack_slave_sch_tbl,
                                           LIN_STACK_TEST_SLAVE_NUM_SCHEDULE);
    assert(FSP_SUCCESS == err);

    /* Open timer */
    err = R_OSTM_Open(&g_timer0_ctrl, &g_timer0_cfg);
    assert(FSP_SUCCESS == err);

    /* Set the master schedule. */
    err = RM_LIN_STACK_ScheduleSet(&g_lin_stack0_ctrl, LIN_SCHEDULE_ID_NORMAL, 0U);
    assert(FSP_SUCCESS == err);

    /* Start timer */
    err = R_OSTM_Start(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    /* calculate_timeout() returns the total timeout of one full schedule cycle. Multiply by 2
     * because in Continuous mode the schedule table repeats automatically, and the example waits
     * two full cycles so that every frame is transferred twice (3 frames x 2 cycles = 6 callbacks). */
    uint32_t timeout = calculate_timeout(&g_lin_stack_master_sch_tbl[LIN_SCHEDULE_ID_NORMAL]) * 2U;

    /* Wait for schedule table run twice in Continuous mode */
    while (g_timer_callback_count < (timeout / RM_LIN_STACK_INTERVAL_TIMER))
    {
        ;
    }

    /* Verify that all frames of both schedule cycles completed on Master and Slave */
    assert(6U == g_lin_stack_test_master_callback_count);
    assert(6U == g_lin_stack_test_slave_callback_count);
    assert(LIN_STACK_EVENT_FRAME_TX_COMPLETE == g_lin_stack_test_master_cb_args.event);
    assert(LIN_STACK_EVENT_FRAME_RX_COMPLETE == g_lin_stack_test_slave_cb_args.event);

    /* Clear flags and events of interrupt */
    clear_flag_event_interrupt();

    /* Switch master schedule. */
    err = RM_LIN_STACK_ScheduleSet(&g_lin_stack0_ctrl, LIN_SCHEDULE_ID_FLEX, 1U);
    assert(FSP_SUCCESS == err);

    /* Total timeout of one FLEX schedule cycle multiplied by 2 to wait for two full cycles
     * in Continuous mode (3 frames x 2 cycles = 6 expected callbacks) */
    timeout = calculate_timeout(&g_lin_stack_master_sch_tbl[LIN_SCHEDULE_ID_FLEX]) * 2U;

    /* Wait for schedule table run twice in Continuous mode */
    while (g_timer_callback_count < (timeout / RM_LIN_STACK_INTERVAL_TIMER))
    {
        ;
    }

    /* Verify that all frames of both schedule cycles completed on Master and Slave */
    assert(6U == g_lin_stack_test_master_callback_count);
    assert(6U == g_lin_stack_test_slave_callback_count);
    assert(LIN_STACK_EVENT_FRAME_TX_COMPLETE == g_lin_stack_test_master_cb_args.event);
    assert(LIN_STACK_EVENT_FRAME_RX_COMPLETE == g_lin_stack_test_slave_cb_args.event);

    /* Stop master schedule. */
    err = RM_LIN_STACK_ScheduleSet(&g_lin_stack0_ctrl, LIN_SCHEDULE_ID_NULL, 0U);
    assert(FSP_SUCCESS == err);

    /* Wait for the frame in progress to finish before restarting the schedule */
    R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MILLISECONDS);

    /* Clear flags and events of interrupt */
    clear_flag_event_interrupt();

    /* Restart master schedule. */
    err = RM_LIN_STACK_ScheduleSet(&g_lin_stack0_ctrl, LIN_SCHEDULE_ID_NORMAL, 0U);
    assert(FSP_SUCCESS == err);

    /* Total timeout of one NORMAL schedule cycle multiplied by 2 to wait for two full cycles
     * in Continuous mode after the schedule is restarted */
    timeout = calculate_timeout(&g_lin_stack_master_sch_tbl[LIN_SCHEDULE_ID_NORMAL]) * 2U;

    /* Wait for schedule table run twice in Continuous mode */
    while (g_timer_callback_count < (timeout / RM_LIN_STACK_INTERVAL_TIMER))
    {
        ;
    }

    /* Stop master schedule. */
    err = RM_LIN_STACK_ScheduleSet(&g_lin_stack0_ctrl, LIN_SCHEDULE_ID_NULL, 0U);
    assert(FSP_SUCCESS == err);

    /* Stop timer */
    err = R_OSTM_Stop(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Verify the data transferred between Master and Slave. Each subscribe buffer must match
     * the corresponding publish buffer after the NORMAL and FLEX schedules have run. */
    assert(0 == memcmp(g_lin_master_frame1, g_lin_slave_frame1, 8U));
    assert(0 == memcmp(g_lin_master_frame2, g_lin_slave_frame2, 8U));
    assert(0 == memcmp(g_lin_master_frame3, g_lin_slave_frame3, 8U));
    assert(0 == memcmp(g_lin_master_frame4, g_lin_slave_frame4, 8U));
    assert(0 == memcmp(g_lin_master_frame5, g_lin_slave_frame5, 8U));
    assert(0 == memcmp(g_lin_master_frame6, g_lin_slave_frame6, 8U));
}

/*******************************************************************************************************************//**
 * @brief Timer callback function. Services the LIN Stack timeouts and advances the master schedule tick.
 * @param[in] p_args Callback arguments
 ***********************************************************************************************************************/
void tick_schedule_callback (timer_callback_args_t * p_args)
{
    g_timer_callback_count++;

    RM_LIN_STACK_TimeoutService(&g_lin_stack0_ctrl);

    RM_LIN_STACK_TimeoutService(&g_lin_stack1_ctrl);

    RM_LIN_STACK_ScheduleTick(&g_lin_stack0_ctrl);
}

/***********************************************************************************************************************
 * Function Name: lin_stack_example_close
 * Description  : Close LIN Stack Master and Slave.
 **********************************************************************************************************************/
void lin_stack_example_close (void)
{
    fsp_err_t err;

    /* Close Slave. */
    err = RM_LIN_STACK_Close(&g_lin_stack1_ctrl);
    assert(FSP_SUCCESS == err);

    /* Close Master. */
    err = RM_LIN_STACK_Close(&g_lin_stack0_ctrl);
    assert(FSP_SUCCESS == err);
}

/***********************************************************************************************************************
 * Function Name: clear_flag_event_interrupt
 * Description  : Clear callback events, callback counters and timer tick counter.
 **********************************************************************************************************************/
void clear_flag_event_interrupt (void)
{
    g_lin_stack_test_master_cb_args.event = LIN_STACK_EVENT_NONE;
    g_lin_stack_test_slave_cb_args.event  = LIN_STACK_EVENT_NONE;

    g_lin_stack_test_master_callback_count = 0U;
    g_lin_stack_test_slave_callback_count  = 0U;
    g_timer_callback_count                 = 0U;
}
