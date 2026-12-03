# Introduction #

This example code to describe the example how to use Guard, Module Standby, Module Reset and MCU Reset features from the BSP.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the BSP example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2Ax MCUs (R7F702300BEBBC-C)
* Piggyback Board: Y-RH850-U2A-516Pin-PB-T1-V1-D016345_06_V04
* Renesas RH850 U2Bx MCUs (R7F70254AFAFABC-C)
* Piggyback Board: Y-RH850-U2B-468Pin-PB-T1-V1-D018177_06_V03
* Renesas RH850 U2Cx MCUs (R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292Pin-PB-T1-V1-D020145_06_V0400
* E2 debugger

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

## Related Collateral References ##

None

# Project Notes #

## Sample Application Block Diagram ##

None

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| ----------- | ----- | ------------------ |
| None        | None  | None               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 MCUs hardware user manual or by the hardware specification of the BSP used and the actual situation when running the sample application.

| Module | Parameter | Default Value | Used Value |
| ------ | --------- | ------------- | ---------- |
| None   | None      | None          | None       |

## API Usage ##

The table below lists the BSP API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_BSP_SoftwareDelay          | Delay for a specific time |
| R_BSP_GuardEnableAccessAll | Enable Guard for all configured Guard modules |
| R_BSP_GuardAccessDisable | Disable Guard for specific module |
| R_BSP_GuardAccessEnable | Enable Guard for specific module |
| R_BSP_ModuleStandbyEnableAll | Enable clock supply for all configured modules |
| R_BSP_ModuleStandbyDisable | Disable clock supply for specific module |
| R_BSP_ModuleStandbyEnable | Enable clock supply for specific module |
| R_BSP_McuResetGetFlags | This function is used to read the register flags from each reset category. If there are more than 1 reset source trigger, the function will return the flag of the highest priority Reset source among those trigger. (Please refer to section **Reset Controller** in HW for the detail of the priority of Reset source). |
| R_BSP_McuResetClearFlags | This function is used to clear all reset states |
| R_BSP_McuSoftwareSystemReset | This function is used to trigger System Reset |
| R_BSP_McuSoftwareApplicationReset | This function is used to trigger Application Reset |
| R_BSP_MODULE_RESET | This macro is used to reset a specific module. |
| R_BSP_MPUEnable | This function enables MPU and set up attributes |
| R_BSP_MPUDisable | This function enables MPU and set up attributes |
| R_BSP_MPURegionCountGet | This function enables MPU and set up attributes |
| R_BSP_MPURegionEnable | This function enables a specific region |
| R_BSP_MPURegionDisable | This function disables a specific region |
| R_BSP_MPUExecuteMemProtectionCheck | This function executes memory protection check for a SPID's specified address area. (Value of SPID for each CPU can be read via register SR0, 1) |
| R_BSP_MPUSetMPIDx | This function sets value for specific MPIDx register (x = 0 to 7) |
| R_BSP_MPURegionSet | This function sets the configuration for a specific region with input from user |
| R_BSP_MPURegionGet | This function gets the configuration of a specific region |
| R_BSP_WakeUpFactorGetAndClear | This function gets Wake Up Factor in DeepStop Mode and Stop Mode |
| R_BSP_WakeupFactorClearAndSet | This function clears and sets wake up source for MCU |
| R_BSP_ModuleStandbyDisableAll | This function disables all Clock supply, preparation for standby |
| R_BSP_McuStandbyModeSet | This function performs a MCU standby mode |
| R_BSP_SpinlockGet | This function acquires a spinlock (blocking) |
| R_BSP_SpinLockRelease | This function release a spinlock |
| R_BSP_QoSBandwidthRegulatorEnable | This function enables the Bandwidth Regulator feature with user input configuration |
| R_BSP_QoSBandwidthRegulatorDisable | This function disables the Bandwidth Regulator feature. |
| R_BSP_QoSTotalReadAccessGet | This function returns total read access of a specific QoS unit. |
| R_BSP_QoSTotalWriteAccessGet | This function returns total write access of a specific QoS unit. |
| R_BSP_QoSNumberofAccessClear | This function clears total number of read/write access and maximum/minimum of read/write access of a specific unit. |
| R_BSP_QoSLatencyMonitorEnable | This function enables the Latency Monitor feature with user input configuration. |
| R_BSP_QoSLatencyMonitorDisable | This function disables the set up of the specific unit. |
| R_BSP_QoSLatencyMonitorStart | This function starts Latency Monitor for the specific unit. |
| R_BSP_QoSLatencyMonitorStop | This function stops Latency Monitor for the specific unit. |
| R_BSP_QoSLatencyMonitorCountClear | This function clears the count registers of the specific unit. |
| R_BSP_OPBTRead | This function reads the value of OPBT in the valid side of Configuration Setting. |
| R_BSP_OPBTVerify | This function verifies the OPBT values on the valid side with the input data. |
| R_BSP_OPBTProgram | This function programs the custom OPBT values to valid side of Configuration Setting Area. |
| R_BSP_DoubleMapValidBankSelect | This function changes the valid bank of the devices when in double map mode. In single map mode, this function has no effect. |

@note The QoS feature is only supported on U2B10 devices hence all the R_BSP_QoS_*** APIs are unavailable on other hardware.

@note To use API R_BSP_OPBTProgram, change option "Enable OPBT Program API" in "BSP CPU Config" stack, under "Configuration Setting" to "True". For more detail about how to flash OPBT using API, please refer section "BSP Option Byte Configuration".

## Verifying operation ##

### Hardware Connections ###

Require a RH850 MCU, E2 debugger to run the project.

### Import Example Project ###

Follow below steps to import this sample program to e2studio:

Step 1: Import example project into e2studio.

![bsp](images/bsp_example_import_project_0.png "[Import] BSP Sample Application Source Project")

Step 2: Choose Existing Project into Workspace.

![bsp](images/bsp_example_import_project_1.png "[Import] BSP Sample Application Select Properties")

Step 3: Select path to \example_projects\bsp\e2studio. Then choose Finish to add project.

![bsp](images/bsp_example_import_project_2.png "[Import] BSP Sample Application Select Project")

Structure of project:

![bsp](images/bsp_example_structure_file_0.png "BSP Structure Folder of Sample Application Project")

Step 4: Generate the source file from the FSP package

![bsp](images/bsp_example_generated_option.png "Generated Option")

The structure folder will be:

![bsp](images/bsp_example_structure_file_1.png "BSP Structure Folder of Sample Application Project")

Step 5: Build project.

![bsp](images/bsp_example_clean_and_build_option.png "Build Project")

Step 6: Run Project with Debug option.

Step 7: Add breakpoint at while loop in hal_entry() function. If those example functions behave correctly, the program will stop here. On the other hand, it will be stuck at abort function.

![bsp](images/bsp_example_result.png "Example Result")