#ifndef COMMON_H_
#define COMMON_H_

#ifndef M_TWOPI
 #define M_TWOPI                                   2.0F * 3.14159265358979F
#endif
#define SSI_EXAMPLE_AUDIO_SAMPLING_FREQUENCY_HZ    (22050U)
#define SSI_EXAMPLE_SAMPLES_TO_TRANSFER            (1024)
#define SSI_EXAMPLE_TONE_FREQUENCY_HZ              (800)
#define SSI_TEST_WAIT_TIMEOUT                      (200)

/* Transfer size in bytes. Both channels use the I2S format, so one frame is one left + one right 16-bit sample
 * (4 bytes) and the driver requires a whole number of frames: 260 bytes = 65 frames. "Frame Word Number" in the
 * configuration only applies to the TDM format and is not used here. */
#define I2S_TEST_BYTES_TO_TRANSMIT                 (260)
#define I2S_TEST_COM_START_WAIT_USEC               (40)

/* Number of 16-bit samples (left + right) carried by one I2S_TEST_BYTES_TO_TRANSMIT transfer. This is the number of
 * samples compared by the data integrity check. It must not exceed SSI_EXAMPLE_SAMPLES_TO_TRANSFER. */
#define SSI_EXAMPLE_VERIFY_SAMPLES                 ((uint32_t) (I2S_TEST_BYTES_TO_TRANSMIT / sizeof(int16_t)))

/* Value used to pre-fill the receive buffer before the slave starts to read. INT16_MIN can never be produced by the
 * sine generator (its range is -INT16_MAX..INT16_MAX), so a sample that still holds this value was never received. */
#define SSI_EXAMPLE_RX_FILL_VALUE                  (INT16_MIN)

/* Overall result of the example, readable from the debugger (Expressions view) at the end of the run. */
typedef enum e_ssi_example_status
{
    SSI_EXAMPLE_STATUS_RUNNING = 0,        ///< Example has not finished yet.
    SSI_EXAMPLE_STATUS_PASS,               ///< Every check passed and the received data matches the transmitted data.
    SSI_EXAMPLE_STATUS_ERR_MASTER_TIMEOUT, ///< Master did not report I2S_EVENT_IDLE in time.
    SSI_EXAMPLE_STATUS_ERR_SLAVE_TIMEOUT,  ///< Slave did not report I2S_EVENT_IDLE in time.
    SSI_EXAMPLE_STATUS_ERR_NO_RX_EVENT,    ///< Slave never reported I2S_EVENT_RX_FULL, no data was received.
    SSI_EXAMPLE_STATUS_ERR_DATA_MISMATCH   ///< Received samples differ from the transmitted samples.
} ssi_example_status_t;

#define I2S_TEST_WAIT_WITH_TIMEOUT(condition)                   \
    g_timeout = SSI_TEST_WAIT_TIMEOUT;                          \
    while ((condition) && (--g_timeout > 0U))                   \
    {                                                           \
        R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MICROSECONDS); \
    }

#endif                                 /* COMMON_H_ */
