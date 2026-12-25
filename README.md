# LOW VOLTAGE MONITOR
## Complete Project Documentation and Developer Handover

---

# 1. Project Introduction

The Low Voltage Monitor is an embedded electronics project built around the STM32G071KBTxN microcontroller.

The main objective is to develop a PCB capable of receiving multiple analog sensor signals, processing them through a microcontroller, and communicating the measured information to an external device.

The PCB includes:

- Four analog sensor input channels.
- An STM32 microcontroller.
- A regulated 3.3V power supply.
- UART communication.
- SWD programming and debugging.
- A hardware reset circuit.
- Signal filtering components.
- Power and signal measurement test points.

The circuit is being designed using KiCad.

The current development stage is schematic completion and PCB footprint assignment.

# 2. Project Objectives

The project aims to achieve the following:

1. Receive analog signals from four external sensor channels.
2. Provide basic filtering for incoming analog signals.
3. Convert analog signals into digital values using the STM32 ADC.
4. Allow firmware development and debugging.
5. Communicate measured data through UART.
6. Provide a stable 3.3V supply for the microcontroller.
7. Provide accessible test points for hardware debugging.
8. Develop a compact PCB suitable for practical implementation.

# 3. System Architecture

The overall system consists of five major sections.

### A. Power Supply Section

Receives external 5V power and generates a regulated 3.3V supply.

### B. Sensor Input Section

Receives four external analog signals and provides basic input filtering.

### C. Microcontroller Section

Uses STM32G071KBTxN to read and process the analog signals.

### D. Communication Section

Provides UART communication with an external computer or USB-to-UART adapter.

### E. Programming and Debugging Section

Provides an SWD interface for programming and debugging the STM32.

## Overall signal flow

External 5V supply
↓
AP2112K-3.3 voltage regulator
↓
3.3V power rail
↓
STM32G071KBTxN

External sensors
↓
Input resistors and capacitors
↓
STM32 ADC inputs
↓
Firmware processing
↓
UART communication
↓
External computer

# 4. Main Components

| Reference | Component | Value / Part number |
|---|---|---|
| U1 | Voltage regulator | AP2112K-3.3 |
| U2 | Microcontroller | STM32G071KBTxN |
| C1 | Capacitor | 1uF |
| C2 | Capacitor | 1uF |
| C3 | Capacitor | 100nF |
| C4 | Capacitor | 4.7uF |
| C5 | Capacitor | 1uF |
| C6 | Reset capacitor | 100nF |
| C7–C10 | Sensor filter capacitors | 10nF |
| R1 | LED resistor | 1k |
| R2–R5 | Sensor input resistors | 1k |
| R6 | Reset pull-up resistor | 10k |
| D1 | LED | Indicator |
| SW1 | Push button | Reset |
| J1 | Power connector | 2-pin |
| J2 | SWD connector | 4-pin |
| J3 | UART connector | 3-pin |
| J4–J7 | Sensor connectors | 2-pin each |
| TP1–TP7 | Test points | Individual nets to be verified |

Note: The component values and assignments above reflect the current design information. Verify the exact capacitor placements and test-point nets against the latest schematic.

# 5. Power Supply Design

## 5.1 Voltage Regulator

The circuit uses the AP2112K-3.3 low-dropout voltage regulator.

Its purpose is to convert the external 5V input into a regulated 3.3V supply.

The 3.3V supply powers the STM32 and other compatible circuit sections.

### Power input connector J1

| Pin | Connection |
|---|---|
| Pin 1 | +5V |
| Pin 2 | GND |

### Regulator U1

| Pin function | Connection |
|---|---|
| VIN | +5V |
| GND | GND |
| VOUT | +3V3 |

### Microcontroller supply

| STM32 pin | Connection |
|---|---|
| Pin 4 | +3V3 |
| Pin 5 | GND |

### Test points

- TP1: 3.3V measurement.
- TP2: 5V measurement.

### Capacitors

C1–C5 are associated with the power supply and decoupling design.

Their exact electrical placement must be verified against the schematic and AP2112K datasheet.

Important design considerations:

- Follow the regulator manufacturer's input and output capacitor recommendations.
- Place decoupling capacitors close to the relevant IC supply pins.
- Maintain a common ground reference.
- Verify the regulator's thermal and current limits for the intended load.

# 6. Microcontroller Section

## 6.1 Selected Microcontroller

STM32G071KBTxN.

The device belongs to the STM32G0 family and uses an Arm Cortex-M0+ processor.

It provides:
- GPIO.
- ADC.
- UART/USART.
- SPI and I2C peripherals.
- Timer peripherals.
- SWD programming and debugging.

The microcontroller is responsible for reading the sensor inputs, processing the measurements through firmware, and transmitting information through UART.

## 6.2 Pin Mapping

| Physical pin | STM32 signal | Assigned function |
|---|---|---|
| 4 | VDD/VDDA | 3.3V supply |
| 5 | VSS/VSSA | Ground |
| 6 | PF2-NRST | Reset |
| 7 | PA0 | Sensor CH1 |
| 8 | PA1 | Sensor CH2 |
| 9 | PA2 | UART TX |
| 10 | PA3 | UART RX |
| 11 | PA4 | Sensor CH3 |
| 12 | PA5 | Sensor CH4 |
| 24 | PA13 | SWDIO |
| 25 | PA14 | SWCLK |

The selected KiCad symbol combines certain supply functions into pins 4 and 5. Confirm the package pinout and symbol mapping before manufacturing.

# 7. Analog Sensor Input Section

The board contains four analog input channels.

Each channel has:
- One external sensor connector.
- One 1k series resistor.
- One 10nF capacitor.
- One STM32 ADC input.

## 7.1 Channel 1

Components:
- J4
- R2 = 1k
- C7 = 10nF

Connections:

J4 pin 1 → R2 → PA0.

C7 connects between the ADC-side signal node and GND.

J4 pin 2 → GND.

## 7.2 Channel 2

Components:
- J5
- R3 = 1k
- C8 = 10nF

Connections:

J5 pin 1 → R3 → PA1.

C8 connects between the ADC-side signal node and GND.

J5 pin 2 → GND.

## 7.3 Channel 3

Components:
- J6
- R4 = 1k
- C9 = 10nF

Connections:

J6 pin 1 → R4 → PA4.

C9 connects between the ADC-side signal node and GND.

J6 pin 2 → GND.

## 7.4 Channel 4

Components:
- J7
- R5 = 1k
- C10 = 10nF

Connections:

J7 pin 1 → R5 → PA5.

C10 connects between the ADC-side signal node and GND.

J7 pin 2 → GND.

## 7.5 Why Are Resistors and Capacitors Used?

The series resistors provide input isolation and limit current during certain transient conditions.

The capacitors provide basic filtering by reducing high-frequency signal variations.

Together, these components form a basic RC low-pass filter.

The approximate cutoff frequency is:

fc = 1 / (2πRC)

For R = 1kΩ and C = 10nF:

fc ≈ 15.9 kHz.

The actual filtering performance also depends on the sensor output impedance and the ADC input characteristics.

Important:
- The sensor output must remain within the permitted STM32 ADC input range.
- All sensors must share a common ground with the board.
- The intended sensor voltage range must be established before connecting real sensors.
- The input protection requirements should be evaluated before hardware testing.

# 8. UART Communication Section

UART is provided for communication between the STM32 and an external computer.

Connector: J3.

### Pin connections

| J3 pin | Connection |
|---|---|
| Pin 1 | GND |
| Pin 2 | STM32 PA2 / UART TX |
| Pin 3 | STM32 PA3 / UART RX |

### External USB-to-UART adapter

| USB-UART adapter | Board |
|---|---|
| RX | J3 pin 2 |
| TX | J3 pin 3 |
| GND | J3 pin 1 |

TX and RX are crossed between the two devices.

Use a compatible 3.3V UART interface.

### Possible firmware functionality

The firmware can:
1. Read ADC values from the four channels.
2. Convert raw ADC readings into engineering units once the sensor calibration is known.
3. Format the readings into UART messages.
4. Transmit the data to a computer.
5. Report diagnostic information.

The communication protocol, baud rate, sampling frequency, and message format are not yet finalized.

# 9. SWD Programming and Debugging

The board uses a four-pin SWD connector designated J2.

SWD stands for Serial Wire Debug.

It allows an external programmer/debugger to program the STM32 and inspect firmware execution.

### J2 pin mapping

| J2 pin | Connection |
|---|---|
| Pin 1 | +3V3 target reference |
| Pin 2 | SWDIO / PA13 |
| Pin 3 | SWCLK / PA14 |
| Pin 4 | GND |

The programmer must use the correct target voltage reference and ground connections.

# 10. Reset Circuit

The reset circuit allows the microcontroller to be restarted manually.

Components:
- R6 = 10kΩ.
- C6 = 100nF.
- SW1 = Push button.

### Connections

R6:
+3V3 → R6 → NRST.

C6:
NRST → C6 → GND.

SW1:
NRST → SW1 → GND.

STM32 PF2-NRST:
Connected to the NRST network.

TP6:
Intended as the NRST measurement point.

### Working principle

The pull-up resistor keeps the reset signal at its normal high level.

Pressing SW1 pulls the reset signal low, resetting the microcontroller.

The capacitor provides additional reset-line filtering. Confirm the reset timing and capacitor arrangement against the STM32 recommendations.

# 11. LED Indicator

D1 is the board's LED indicator.

R1 is a 1kΩ resistor associated with the LED.

The LED can be used as a visual status indicator.

Possible firmware uses:
- Power/status indication.
- Firmware running indication.
- Sensor measurement activity.
- Error indication.

The exact LED polarity, connection, and control pin must be checked in the schematic.

# 12. Test Points

Test points allow developers to measure important electrical signals during hardware debugging.

Known intended assignments:

| Test point | Intended purpose |
|---|---|
| TP1 | 3.3V |
| TP2 | 5V |
| TP3 | UART-related signal |
| TP4 | UART-related signal |
| TP5 | Ground |
| TP6 | NRST |
| TP7 | Verify actual assignment |

TP3 and TP4 should be checked to identify which is TX and which is RX.

TP5 and TP7 also need confirmation from the actual schematic.

# 13. KiCad Design Progress

The hardware design was developed using KiCad.

The schematic includes the following sections:

- STM32G071KBTxN microcontroller.
- AP2112K-3.3 voltage regulator.
- 5V power input.
- Four analog sensor input channels.
- RC input filtering.
- UART communication interface.
- SWD programming and debugging interface.
- Reset circuit.
- LED indicator.
- Test points.

### Design Verification

- Schematic Electrical Rules Check (ERC): 0 errors.
- PCB Design Rules Check (DRC): 0 errors.
- Schematic-to-PCB component transfer completed.
- PCB component placement and routing completed.

Zero ERC and DRC errors indicate that the configured KiCad checks passed. They do not independently guarantee complete electrical correctness.

# 14. Firmware Development

Firmware was developed using STM32CubeIDE for the STM32G071KBTxN microcontroller.

### ADC Configuration

- ADC resolution: 12-bit.
- ADC conversion mode: Scan.
- Number of channels: 4.
- ADC channels: ADC1_IN0, ADC1_IN1, ADC1_IN4 and ADC1_IN5.
- Sampling configuration: 160.5 ADC cycles.
- Sample averaging: 8 samples per channel.

### Pin Mapping

| Function | STM32 Pin |
|---|---|
| ADC Channel 1 | PA0 |
| ADC Channel 2 | PA1 |
| UART TX | PA2 |
| UART RX | PA3 |
| ADC Channel 3 | PA4 |
| ADC Channel 4 | PA5 |
| SWDIO | PA13 |
| SWCLK | PA14 |
| Reset | PF2/NRST |

### Voltage Conversion

The firmware converts ADC readings into millivolts using:

`Voltage (mV) = ADC Value × 3300 / 4095`

This calculation assumes a 3300 mV ADC reference supply.

The displayed values represent the estimated voltage at the MCU ADC input pins. Sensor-specific scaling and calibration have not yet been defined.

### UART Configuration

- Interface: USART2.
- Baud rate: 115200.
- Data format: 8 data bits, no parity, 1 stop bit.
- Transmission: ADC readings and system status.

### Firmware Diagnostics

The firmware includes:

- ADC acquisition status checking.
- ADC error counting.
- Zero-value handling when an ADC sequence fails.
- UART status reporting.
- Four-channel voltage reporting.

# 15. Python Serial Monitoring Application

A Python application was developed to receive and interpret the STM32 UART output.

### Features

- Serial communication using PySerial.
- Configurable COM port.
- 115200 baud configuration.
- Parsing of four-channel voltage readings.
- Display of system status.
- ADC error reporting.
- Invalid serial-data handling.
- Simulation mode for software testing.

The application supports simulation mode and a real serial communication mode.

Physical UART communication has not yet been validated because a physical STM32 board is not available.

# 16. Software Build and Testing

### STM32 Firmware Build

The firmware was successfully compiled using STM32CubeIDE.

The build completed without compilation errors.

### Python Unit Testing

Automated tests were implemented using Python's `unittest` framework.

Command:

`python -m unittest -v test_serial_monitor.py`

Test cases:

1. Valid serial data parsing.
2. ADC error status handling.
3. Invalid serial data handling.

Result:

- Total tests: 3.
- Passed: 3.
- Failed: 0.

These tests verify the Python application's parsing and status-handling logic using software test data. They do not constitute physical ADC or UART hardware validation.

# 17. Remaining Development and Validation

The following items remain open:

1. Define the exact sensors connected to CH1–CH4.
2. Establish sensor output voltage ranges.
3. Determine sensor-specific scaling and calibration.
4. Validate ADC readings using actual input signals.
5. Verify physical UART communication.
6. Validate the complete system using the physical hardware.
7. Confirm the actual ADC reference voltage for accurate measurements.

The PCB design checks and firmware software tests have been completed, but physical hardware validation remains outstanding.

# 18. Final Project Summary

The STM32-Based Four-Channel Low-Voltage Monitoring System is an embedded monitoring project built around the STM32G071KBTxN microcontroller.

### Hardware Design

- Four analog input channels.
- 5V input and 3.3V regulation.
- STM32G071KBTxN microcontroller.
- UART communication interface.
- SWD programming interface.
- Reset circuit.
- RC input filtering.
- LED indicator and test points.

### Firmware

- Four-channel 12-bit ADC acquisition.
- Eight-sample averaging.
- Millivolt conversion.
- UART data transmission.
- ADC error monitoring.
- System status reporting.

### Software

- Python serial monitoring application.
- PySerial integration.
- Serial-data parsing.
- Simulation mode.
- Automated unit tests.

### Current Project Status

| Area | Status |
|---|---|
| KiCad schematic | Completed |
| PCB layout | Completed |
| ERC verification | 0 errors |
| DRC verification | 0 errors |
| STM32 firmware | Successfully built |
| Python serial monitor | Implemented |
| Python unit tests | 3/3 passed |
| Physical hardware validation | Pending |

**Project focus:** Embedded firmware development, four-channel analog acquisition, UART communication, and Python-based monitoring.