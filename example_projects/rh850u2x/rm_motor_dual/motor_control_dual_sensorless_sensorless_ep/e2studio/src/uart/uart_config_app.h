/* ${REA_DISCLAIMER_PLACEHOLDER} */

#ifndef UART_CONFIG_APP_H
#define UART_CONFIG_APP_H

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * @brief Logging UART Instance.
 **********************************************************************************************************************/
#ifndef LOGGING_TRANSMIT_API
 #define LOGGING_TRANSMIT_INTERFACE      g_uart0
#endif

#ifndef LOGGING_TRANSMIT_BUFFER_SIZE
 #define LOGGING_TRANSMIT_BUFFER_SIZE    2048
#endif

#ifndef LOGGING_LEVEL
 #define LOGGING_LEVEL                   LOG_LEVEL_INFO
#endif

#endif                                 /* UART_CONFIG_APP_H */
