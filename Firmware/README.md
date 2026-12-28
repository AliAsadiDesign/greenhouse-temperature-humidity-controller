# Firmware

## Overview

This folder contains the firmware for the greenhouse temperature and humidity controller. The program was written in C for the **ATmega8** microcontroller and developed with **CodeVisionAVR 3.12 Advanced**.

The source code is the main reference for understanding and rebuilding the firmware. The HEX file is the compiled program image, while the PRJ file stores the CodeVisionAVR project and compiler configuration.

## Files

| File | Description |
|---|---|
| `Controller program.c` | Main C source code, including sensor communication, display handling, menu logic, settings storage, and relay control. |
| `Controller program.prj` | CodeVisionAVR project file. It references the C source and records the target and build settings. |
| `Controller program.hex` | Compiled Intel HEX firmware image for programming the microcontroller. |

## Development configuration

- **Microcontroller:** ATmega8
- **CPU clock:** 8 MHz
- **IDE/compiler:** CodeVisionAVR 3.12 Advanced
- **Program language:** C
- **Configured optimization:** Optimize for size
- **Configured data stack:** 256 bytes

The project file records a previous successful build report with no compiler errors or warnings. This is historical project information; the HEX file has not been independently rebuilt or compared against the current source as part of this repository review.

## Firmware functions

### Sensor communication

- Communicates with the AM2301 temperature and humidity sensor using a timing-based, single-wire data-reading routine.
- Uses the ATmega8 external interrupt and Timer1 to measure signal timing.
- Requests a new sensor reading periodically (approximately every two seconds).
- Checks the received data checksum before accepting the decoded reading.

### Temperature and humidity control

- Controls two independent relay outputs:
  - Humidity control output.
  - Temperature control output.
- Uses separate upper and lower thresholds to provide hysteresis and avoid rapid relay switching.
- Applies configurable temperature and humidity correction values.
- Keeps both relay outputs switched off during the detected sensor-disconnection condition.

### User interface and settings

- Displays temperature and relative humidity on a two-digit, multiplexed 7-segment display.
- Provides a button-operated menu for viewing and changing:
  - High and low temperature limits.
  - High and low humidity limits.
  - Temperature correction.
  - Humidity correction.
- Stores the configurable values in the ATmega8 EEPROM so they can be retained after power is removed.
- Displays an error indication when the sensor connection is detected as lost.

## Build and programming

1. Open `Controller program.prj` in CodeVisionAVR 3.12 Advanced.
2. Confirm that the selected target is ATmega8 and the CPU clock is configured as 8 MHz.
3. Build the project to generate a firmware image.
4. Program the ATmega8 using the generated HEX file and a compatible AVR programmer.

Before programming a physical controller, confirm the device configuration and fuse settings for the specific hardware. The project file contains programmer/fuse-related settings; these should not be applied blindly to a different board.

## Notes

- The source code and project settings are provided to document the firmware implementation.
- The HEX file is included as the compiled firmware image.
- The firmware was developed for the controller hardware documented in this repository. Pin assignments and peripheral connections should be checked against the hardware schematic before adapting the code to another board.
