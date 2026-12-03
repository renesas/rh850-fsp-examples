# Introduction #

This example code describes the sample program for the Time Protection Timer (TPTM) module based on Renesas RH850 U2x microcontrollers.

The TPTM module provides timing-protection functions. Each CPU has one timer set consisting of two interval timers, one free-run timer, and two up timers. [4]

This example demonstrates:

- TPTM free-run timer operation.
- TPTM interval timer operation with callback handling.
- TPTM up timer operation using the local PE control channel.
- Counter start, stop, restart, status monitoring, and compare-match verification.

**Note**: The targeted software for this application is only to be used as reference purposes. Renesas Electronics Corporation does not guarantee operation in all environments. Please evaluate the software thoroughly in a suitable target environment before use.

## Required Resources ##

To build and run the TPTM example project, the following resources are needed.

### Hardware

- Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
- Common Main Board for RH850 MCUs (Y-COMMON-MB-T1-V1)
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version v1.1.0 or later.
- e2studio 2026-10.1 or later.
- Compiler CCRH v2.08.00
- Example project: `r_tptm_ep`.

#### Related Collateral References ####

- RH850 U2x Hardware User's Manual
- FSP User Manual
- Example project: `r_tptm_ep`

#### Related Collateral References ####

None.

## FSP Modules Used ##

| Module Name | Usage | Searchable Keyword |
| --- | --- | --- |
| `r_tptm` | Provides the driver interface for the Time Protection Timer peripheral, including interval timer, free-run timer, and up timer operation. | TPTM, Time Protection Timer, `r_tptm` |

## API Usage ##

The table below lists the TPTM APIs used at the application layer by this example project.

| API Name | Usage |
| --- | --- |
| `R_TPTM_Open` | Initializes a TPTM timer channel using the selected configuration. |
| `R_TPTM_CallbackSet` | Registers the callback function for timer events. |
| `R_TPTM_Start` | Starts the timer counter. |
| `R_TPTM_StatusGet` | Gets the current counter value, counter state, and comparison-match status. |
| `R_TPTM_ClearFlagInterrupt` | Clears the interval timer interrupt flag. |
| `R_TPTM_Stop` | Stops the timer counter. |
| `R_TPTM_Restart` | Restarts the timer counter from its current counter value. |
| `R_TPTM_Close` | De-initializes the TPTM timer channel. |

# Project Notes #

## Sample Application Block Diagram ##

```text
                     +------------------------+
                     |      TPTM Module       |
                     +------------------------+
                         |        |        |
                         v        v        v
                   Interval    Free-run   Up Timer
                    Timer       Timer
                 (down count) (up count) (up count)
                         |        |        |
                         v        v        v
                    Underflow   Counter  Compare-match
                    Callback    Status      Status
                         \        |        /
                          \       |       /
                           v      v      v
                      Application Verification
```

## Interval Timer Operation ##

The interval timer is initialized with the configured initial counter value, `TPTM_COUNTER_ININT` (`0x50`), and started in interval mode.

The application registers `tptm_callback()` using `R_TPTM_CallbackSet()`. When an underflow event occurs, the callback clears the interrupt flag, stops the interval timer, and updates `tptm_flag` to `true`. The application waits for and verifies this flag update. [1][4]

## Free-run Timer Operation ##

The free-run timer is initialized and its counter value is verified against `TPTM_COUNTER_ININT` (`0x50`).

The application starts the timer, obtains its status, and verifies that the counter state is `TPTM_COUNTER_STATE_ENABLED`. It then stops the timer and verifies `TPTM_COUNTER_STATE_STOPPED`.

Finally, the application saves the current counter value, calls `R_TPTM_Restart()`, and verifies that counting resumes from the current value. [1][4]

## Up Timer Operation ##

The up timer example uses a local PE control channel. The application starts the timer and verifies that its state is `TPTM_COUNTER_STATE_ENABLED`.

For MCU groups other than RH850 U2A, the application also verifies compare-match status for comparison values 0 through 3. The timer is then stopped, restarted, and verified to resume counting from its current value. [1][4]

## Verifying Operation ##

### Hardware Connections ###

The TPTM module does not use external I/O pins. No external signal wiring is required for this example. [4]

Connect the E2 Debugger to the target board according to the target board documentation.

### Running the Example ###

1. Import the `r_tptm_ep` project into e2 studio.

2. Build the project.

3. Connect the E2 Debugger and flash the project to the RH850 U2x target board.

4. Start a debug session and run the application.

   The `hal_entry()` function calls `tptm_example()`. The application executes the free-run timer example, interval timer example, and up timer example. [1]

## Free-run Timer Example ##

1. **Checkpoint 1:** Verify that `R_TPTM_Open()` returns `FSP_SUCCESS`.

   ![TPTM Free-run Timer Checkpoint 1](images/tptm_free_run_ex_cp1.png "TPTM Free-run Timer Example Checkpoint 1")

2. **Checkpoint 2:** Verify that the initial counter value is `TPTM_COUNTER_ININT` (`0x50`).

   ![TPTM Free-run Timer Checkpoint 2](images/tptm_free_run_ex_cp2.png "TPTM Free-run Timer Example Checkpoint 2")

3. **Checkpoint 3:** Verify that the free-run timer starts and the counter begins counting.

   ![TPTM Free-run Timer Checkpoint 3](images/tptm_free_run_ex_cp3.png "TPTM Free-run Timer Example Checkpoint 3")

4. **Checkpoint 4:** Verify that the free-run timer state is `TPTM_COUNTER_STATE_ENABLED`.

   ![TPTM Free-run Timer Checkpoint 4](images/tptm_free_run_ex_cp4.png "TPTM Free-run Timer Example Checkpoint 4")

5. **Checkpoint 5:** Verify that the counter value changes while the timer is running.

   ![TPTM Free-run Timer Checkpoint 5](images/tptm_free_run_ex_cp5.png "TPTM Free-run Timer Example Checkpoint 5")

6. **Checkpoint 6:** Call `R_TPTM_Stop()` and verify that the timer state is `TPTM_COUNTER_STATE_STOPPED`.

   ![TPTM Free-run Timer Checkpoint 6](images/tptm_free_run_ex_cp6.png "TPTM Free-run Timer Example Checkpoint 6")

7. **Checkpoint 7:** Call `R_TPTM_Restart()` and verify that the counter resumes counting from its current value.

   ![TPTM Free-run Timer Checkpoint 7](images/tptm_free_run_ex_cp7.png "TPTM Free-run Timer Example Checkpoint 7")

## Interval Timer Example ##

1. **Checkpoint 1:** Verify that `R_TPTM_Open()` returns `FSP_SUCCESS` for the interval timer.

   ![TPTM Interval Timer Checkpoint 1](images/tptm_interval_timer_ex_cp1.png "TPTM Interval Timer Example Checkpoint 1")

2. **Checkpoint 2:** Verify that the initial interval timer counter value is `TPTM_COUNTER_ININT` (`0x50`).

   ![TPTM Interval Timer Checkpoint 2](images/tptm_interval_timer_ex_cp2.png "TPTM Interval Timer Example Checkpoint 2")

3. **Checkpoint 3:** Verify that `tptm_callback()` is registered and that the interval timer starts successfully.

   ![TPTM Interval Timer Checkpoint 3](images/tptm_interval_timer_ex_cp3.png "TPTM Interval Timer Example Checkpoint 3")

4. **Checkpoint 4:** Verify that the underflow event invokes `tptm_callback()` and updates `tptm_flag` to `true`.

   ![TPTM Interval Timer Checkpoint 4](images/tptm_interval_timer_ex_cp4.png "TPTM Interval Timer Example Checkpoint 4")

## Up Timer Example ##

1. **Checkpoint 1:** Verify that `R_TPTM_Open()` returns `FSP_SUCCESS` for the up timer.

   ![TPTM Up Timer Checkpoint 1](images/tptm_up_timer_ex_cp1.png "TPTM Up Timer Example Checkpoint 1")

2. **Checkpoint 2:** Verify that the initial up timer counter value is `TPTM_COUNTER_ININT` (`0x50`).

   ![TPTM Up Timer Checkpoint 2](images/tptm_up_timer_ex_cp2.png "TPTM Up Timer Example Checkpoint 2")

3. **Checkpoint 3:** Verify that the up timer starts successfully and its state is `TPTM_COUNTER_STATE_ENABLED`.

   ![TPTM Up Timer Checkpoint 3](images/tptm_up_timer_ex_cp3.png "TPTM Up Timer Example Checkpoint 3")

4. **Checkpoint 4:** Verify the comparison-match status for comparison value 0.

   ![TPTM Up Timer Checkpoint 4](images/tptm_up_timer_ex_cp4.png "TPTM Up Timer Example Checkpoint 4")

5. **Checkpoint 5:** Verify the comparison-match status for comparison value 1.

   ![TPTM Up Timer Checkpoint 5](images/tptm_up_timer_ex_cp5.png "TPTM Up Timer Example Checkpoint 5")

6. **Checkpoint 6:** Verify the comparison-match status for comparison value 2.

   ![TPTM Up Timer Checkpoint 6](images/tptm_up_timer_ex_cp6.png "TPTM Up Timer Example Checkpoint 6")

7. **Checkpoint 7:** Verify the comparison-match status for comparison value 3.

   ![TPTM Up Timer Checkpoint 7](images/tptm_up_timer_ex_cp7.png "TPTM Up Timer Example Checkpoint 7")

8. Call `R_TPTM_Stop()` and verify that the up timer state is `TPTM_COUNTER_STATE_STOPPED`.

9. Call `R_TPTM_Restart()` and verify that the up timer changes to `TPTM_COUNTER_STATE_ENABLED` and resumes counting.
