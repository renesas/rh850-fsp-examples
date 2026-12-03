#include "uart_ep.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define UART_RX_LINE_BUFFER_SIZE     (64U)
#define UART_TEST_PAYLOAD_DEFAULT    (10U)
#define UART_TEST_PAYLOAD_MAX        (32U)

static volatile bool         g_uart_tx_done       = false;
static volatile bool         g_uart_command_ready = false;
static volatile bool         g_uart_overflow      = false;
static volatile uart_event_t g_uart_error_event   = UART_EVENT_TX_COMPLETE;

/* The SCI3 driver stores one received byte into this buffer for each read request. */
static uint8_t  g_uart_rx_byte = 0U;
static char     g_uart_rx_line[UART_RX_LINE_BUFFER_SIZE];
static uint32_t g_uart_rx_index = 0U;

static fsp_err_t uart_start_receive(void);
static fsp_err_t uart_write_blocking(uint8_t const * p_data, uint32_t length);
static fsp_err_t uart_write_string(char const * p_text);
static void      process_received_char(uint8_t rx_byte);
static void      process_uart_command(void);
static bool      parse_test_command(char const * p_command, uint32_t * p_repeat_count, uint32_t * p_payload_size);
static void      build_test_payload(uint8_t * p_payload, uint32_t payload_size, uint32_t frame_index);
static void      run_uart_transfer_test(uint32_t repeat_count, uint32_t payload_size);
static fsp_err_t uart_write_u32(uint32_t value);

/* Open SCI3 UART, arm the first receive, and print the usage banner. */
fsp_err_t uart_ep_init (void)
{
    fsp_err_t err = FSP_SUCCESS;

    err = g_uart0.p_api->open(g_uart0.p_ctrl, g_uart0.p_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = uart_start_receive();
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    (void) uart_write_string("\r\n=== SCI3 UART example ===\r\n");
    (void) uart_write_string("Objectives:\r\n");
    (void) uart_write_string("1. Initialize SCI3 UART\r\n");
    (void) uart_write_string("2. Transmit and receive data over UART\r\n");
    (void) uart_write_string("3. Perform basic processing on received data\r\n");
    (void) uart_write_string("Command format:\r\n");
    (void) uart_write_string("  <repeat_count>\r\n");
    (void) uart_write_string("  <repeat_count> <payload_size>\r\n");
    (void) uart_write_string("Examples: 5, 5 10\r\n");
    (void) uart_write_string("Default payload size is 10 bytes.\r\n\r\n");

    return FSP_SUCCESS;
}

/* Handle deferred command parsing and report asynchronous UART errors. */
void uart_ep_process (void)
{
    if (g_uart_command_ready)
    {
        /* The callback only marks a full line as ready */
        g_uart_command_ready = false;
        process_uart_command();
    }

    if (UART_EVENT_TX_COMPLETE != g_uart_error_event)
    {
        uart_event_t error_event = g_uart_error_event;
        g_uart_error_event = UART_EVENT_TX_COMPLETE;

        if (UART_EVENT_ERR_PARITY == error_event)
        {
            (void) uart_write_string("UART error: parity\r\n");
        }
        else if (UART_EVENT_ERR_FRAMING == error_event)
        {
            (void) uart_write_string("UART error: framing\r\n");
        }
        else if (UART_EVENT_BREAK_DETECT == error_event)
        {
            (void) uart_write_string("UART error: break detect\r\n");
        }
        else if (UART_EVENT_ERR_OVERRUN == error_event)
        {
            (void) uart_write_string("UART error: overrun\r\n");
        }
        else
        {
            (void) uart_write_string("UART error: other\r\n");
        }
    }

    if (g_uart_overflow)
    {
        g_uart_overflow = false;
        (void) uart_write_string("Warning: command buffer overflow, input has been reset.\r\n");
    }
}

/* User callback */
void user_uart_callback (uart_callback_args_t * p_args)
{
    if (NULL == p_args)
    {
        return;
    }

    if (UART_EVENT_RX_COMPLETE == p_args->event)
    {
        process_received_char(g_uart_rx_byte);

        /* Start the next 1-byte read right away so incoming characters are not missed. */
        (void) uart_start_receive();
    }
    else if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        g_uart_tx_done = true;
    }
    else
    {
        g_uart_error_event = p_args->event;
        (void) uart_start_receive();
    }
}

/* Queue one byte of reception  */
static fsp_err_t uart_start_receive (void)
{
    /* This example uses a 1-byte receive scheme and builds the command line in software. */
    return g_uart0.p_api->read(g_uart0.p_ctrl, &g_uart_rx_byte, 1U);
}

/* Send one UART buffer and wait until the driver reports TX complete. */
static fsp_err_t uart_write_blocking (uint8_t const * p_data, uint32_t length)
{
    fsp_err_t err = FSP_SUCCESS;

    if ((NULL == p_data) || (0U == length))
    {
        return FSP_ERR_ASSERTION;
    }

    g_uart_tx_done = false;
    err            = g_uart0.p_api->write(g_uart0.p_ctrl, p_data, length);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    while (!g_uart_tx_done)
    {
        /* The TX complete callback releases this wait. */
    }

    return FSP_SUCCESS;
}

/* Small string wrapper used by the banner, status messages, and help text. */
static fsp_err_t uart_write_string (char const * p_text)
{
    if (NULL == p_text)
    {
        return FSP_ERR_ASSERTION;
    }

    return uart_write_blocking((uint8_t const *) p_text, (uint32_t) strlen(p_text));
}

/* Build a line-oriented command buffer from a stream of received bytes. */
static void process_received_char (uint8_t rx_byte)
{
    if (g_uart_command_ready)
    {
        /* Drop additional bytes until the main loop consumes the current command. */
        g_uart_overflow = true;

        return;
    }

    if (('\r' == rx_byte) || ('\n' == rx_byte))
    {
        if (g_uart_rx_index > 0U)
        {
            /* Terminate the line in-place */
            g_uart_rx_line[g_uart_rx_index] = '\0';
            g_uart_command_ready            = true;
            g_uart_rx_index                 = 0U;
        }

        return;
    }

    if (g_uart_rx_index < (UART_RX_LINE_BUFFER_SIZE - 1U))
    {
        g_uart_rx_line[g_uart_rx_index] = (char) rx_byte;
        g_uart_rx_index++;
    }
    else
    {
        g_uart_rx_index = 0U;
        g_uart_overflow = true;
    }
}

/* Accept either "<repeat_count>" or "<repeat_count> <payload_size>". */
static bool parse_test_command (char const * p_command, uint32_t * p_repeat_count, uint32_t * p_payload_size)
{
    char   * p_end        = NULL;
    uint32_t repeat_count = 0U;
    uint32_t payload_size = UART_TEST_PAYLOAD_DEFAULT;

    if ((NULL == p_command) || (NULL == p_repeat_count) || (NULL == p_payload_size))
    {
        return false;
    }

    repeat_count = (uint32_t) strtoul(p_command, &p_end, 10);
    if ((p_end == p_command) || (0U == repeat_count))
    {
        return false;
    }

    while (' ' == *p_end)
    {
        p_end++;
    }

    if ('\0' != *p_end)
    {
        payload_size = (uint32_t) strtoul(p_end, &p_end, 10);
        if (0U == payload_size)
        {
            return false;
        }

        while (' ' == *p_end)
        {
            p_end++;
        }
    }

    if ('\0' != *p_end)
    {
        return false;
    }

    if (payload_size > UART_TEST_PAYLOAD_MAX)
    {
        return false;
    }

    *p_repeat_count = repeat_count;
    *p_payload_size = payload_size;

    return true;
}

/* Generate a simple rotating ASCII payload */
static void build_test_payload (uint8_t * p_payload, uint32_t payload_size, uint32_t frame_index)
{
    uint32_t index = 0U;

    if ((NULL == p_payload) || (0U == payload_size))
    {
        return;
    }

    for (index = 0U; index < payload_size; index++)
    {
        p_payload[index] = (uint8_t) ('A' + ((frame_index + index) % 26U));
    }
}

/* Run the requested transmit test and print summary  */
static void run_uart_transfer_test (uint32_t repeat_count, uint32_t payload_size)
{
    uint32_t frame_index = 0U;
    uint8_t  payload[UART_TEST_PAYLOAD_MAX];

    (void) uart_write_string("Start transfer test: ");
    (void) uart_write_u32(repeat_count);
    (void) uart_write_string(" frame(s), ");
    (void) uart_write_u32(payload_size);
    (void) uart_write_string(" byte(s) per frame.\r\n");

    for (frame_index = 0U; frame_index < repeat_count; frame_index++)
    {
        build_test_payload(payload, payload_size, frame_index);
        (void) uart_write_blocking(payload, payload_size);
    }

    (void) uart_write_string("\r\nTransfer test done: sent ");
    (void) uart_write_u32(repeat_count * payload_size);
    (void) uart_write_string(" byte(s) in ");
    (void) uart_write_u32(repeat_count);
    (void) uart_write_string(" frame(s).\r\n");
}

/* Print a uint32 value */
static fsp_err_t uart_write_u32 (uint32_t value)
{
    char     buffer[11];
    uint32_t digit_count = 0U;
    uint32_t index       = 0U;

    if (0U == value)
    {
        return uart_write_string("0");
    }

    while (value > 0U)
    {
        buffer[digit_count] = (char) ('0' + (value % 10U));
        value              /= 10U;
        digit_count++;
    }

    for (index = 0U; index < (digit_count / 2U); index++)
    {
        char temp = buffer[index];
        buffer[index] = buffer[digit_count - 1U - index];
        buffer[digit_count - 1U - index] = temp;
    }

    return uart_write_blocking((uint8_t const *) buffer, digit_count);
}

/* Dispatch the completed command line into help text or a transfer test request. */
static void process_uart_command (void)
{
    uint32_t repeat_count = 0U;
    uint32_t payload_size = UART_TEST_PAYLOAD_DEFAULT;

    if (0 == strcmp(g_uart_rx_line, "help"))
    {
        (void) uart_write_string("Command list:\r\n");
        (void) uart_write_string("  <repeat_count>         : send 10 bytes repeatedly\r\n");
        (void) uart_write_string("  <repeat_count> <bytes> : send <bytes> repeatedly\r\n");
        (void) uart_write_string("  help                   : show help information\r\n");
        (void) uart_write_string("Examples: 5, 5 10\r\n");
        (void) uart_write_string("Payload size range: 1..32 bytes\r\n");
    }
    else if (parse_test_command(g_uart_rx_line, &repeat_count, &payload_size))
    {
        run_uart_transfer_test(repeat_count, payload_size);
    }
    else
    {
        (void) uart_write_string("Invalid command.\r\n");
        (void) uart_write_string("Use: <repeat_count> or <repeat_count> <payload_size>\r\n");
        (void) uart_write_string("Example: 5 or 5 10\r\n");
    }

    g_uart_rx_line[0] = '\0';
}
