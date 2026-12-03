# Introduction #

This example code demonstrates a sample audio program.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Audio example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C MCU board (or compatible hardware)
* Common Main Board for RH850 U2Cx (Y-COMMON-MB-T1-V1)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1 (or equivalent)
* Codec WM8960 add-on board (e.g., WM8960 Audio HAT or compatible hardware)
* E2 debugger
* USB cable
* Connection wires

### Software ###

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

# Project Notes #

## Sample Application Block Diagram ##

![audio](images/example.png "Audio Block Record"){width=50%}

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.


| Module Name     | Usage                                                                                  | Searchable Keyword |
|-----------------|----------------------------------------------------------------------------------------|--------------------|
| rm_audio        | Audio middleware for the U2C8 MCU. Manages audio record interface                       | AUDIO              |
| r_ssi           | Used for transmitting/receiving digital audio.                                         | SSIF               |
| r_ioport        | Pin configuration and initialization                                                   | IOPORT             |
| r_taud          | Provides clock signals (like BCLK, ACK) for syncing audio data transmission.           | TAUD               |
| r_iic_b_master    | Sends I2C commands to configure the WM8960 audio codec.                                | IIC B Master         |
| r_dmac          | Transfers data between buffer and SSI using DMA                                        | DMAC               |

---

## Operation ##

### Main Features Demonstrated ###

- **Audio Record:**
  This example demonstrates how to capture PCM (Pulse Code Modulation) audio data using the audio middleware and then play it back.
  The example project first records audio samples from the microphone and stores them into a PCM buffer in memory.
  Once recording is complete, the buffered PCM data is transmitted to the audio codec, where it is converted into an analog signal and output through the speaker or headphones.

### Module Configuration Notes ###

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2C8 MCUs hardware user manual or by the hardware specification of the ssi used and the actual situation when running the sample application.

The Audio Middleware currently supports only the WM8960 codec for record.
To use the middleware, follow these steps:
1. Add the Timer Driver stack to provide clock for SSIBCK in SSI driver.

   Configuration for Taud master module.

   ![audio](images/config_taud_master.png){width=40%}

   Configuration for Taud slave module.

   ![audio](images/config_taud_slave.png){width=40%}

2. Add Audio stack to enable record functionality.
   Add the I2C B Master Driver stack to configure for enabling the communication codec type controlled by I2C.
   Set the correct I2C address (0x1A) of the WM8960 codec.

   ![audio](images/config_audio.png){width=40%}

### Hardware Connections ###

To establish audio communication, connect the WM8960 Audio HAT to the RH850 U2C8 board using the SSIF interface for audio data and the I2C interface for control, as detailed in the following table.

| Functional Pins | RH850 U2C8 Piggy Board                       | WM8960 Audio HAT |
| --------------- | ------------------------------------------- | ---------------- |
| 5V              | 5V                                          | 5V (Pin 2)       |
| GND             | GND                                         | GND (Pin 14)     |
| BCK            | P21_0 (CN13 73)                             | P18 (Pin 12)     |
| LRCK           | P21_1 (CN13 74)                             | P19 (Pin 35)     |
| RXD             | P20_12 (CN13 70)                            | P20 (Pin 38)     |
| TXD             | P21_3 (CN13 78)                             | P21 (Pin 40)     |
| SDA             | P17_4 (CN13 39)                             | P02 (Pin 03)     |
| SCL             | P17_5 (CN13 34)                             | P03 (Pin 05)     |
| SSIF ACK        | P20_0 (CN13 56) -> P17_2 (CN13 42) (TAUD0O2) | -                |

---

### Running the Example
1. Flash the project to the RH850 U2C8 board.
2. Speak into the microphone for approximately 0.5 to 0.6 seconds.

   Note: The recording buffer holds 50000 16-bit samples, which corresponds to approximately 0.57 seconds of stereo audio at a 44.1 kHz sample rate.

3. After recording completes, the example project automatically plays back the recorded buffer.
4. Connect the speaker or headphone to codec hardware to check the sound from the buffer record data. You should hear approximately 0.5 to 0.6 seconds of the audio you recorded into the microphone.


## API Usage ##

The table below lists the AUDIO APIs used by this example project.

| API Name          | Usage                                                                                                 |
| ----------------- | ----------------------------------------------------------------------------------------------------- |
| RM_Audio_Open     | Configures the WM8960 codec over I2C and initializes the audio interface for playback and recording. |
| RM_Audio_Playback | Transmits the audio buffer for playback. The length parameter is specified in bytes                  |
| RM_Audio_Record   | Records audio data into the specified buffer. The length parameter is specified in bytes.            |
| RM_Audio_Close    | Releases the SSI and DMAC resources used by the audio interface.                                     |

---
