# STM32-Based Low Voltage Monitor

## Project Overview

An STM32G071KBTxN-based four-channel analog monitoring platform designed using KiCad.

The system is intended to acquire analog sensor signals, process ADC measurements and transmit the acquired data through UART.

## Hardware Features

- STM32G071KBTxN microcontroller
- Four analog sensor input channels
- AP2112K-3.3V voltage regulator
- RC input filtering
- UART communication interface
- SWD programming and debugging
- Hardware reset circuit
- LED status indicator
- Hardware measurement test points

## Tools Used

- KiCad 10 – Schematic and PCB design
- STM32CubeIDE – Planned firmware development
- GitHub – Version control and project documentation

## Project Progress

- [x] Schematic design
- [x] Component footprint assignment
- [x] PCB placement and routing
- [x] Design Rules Check
- [x] Gerber generation
- [x] Drill file generation
- [ ] STM32 firmware development
- [ ] Four-channel ADC testing
- [ ] UART communication testing
- [ ] Hardware validation

## Hardware Architecture

External 5V Supply → 3.3V Regulator → STM32G071KBTxN

Four Analog Inputs → RC Filters → STM32 ADC → Firmware Processing → UART Output

## Repository Structure

- Hardware: KiCad schematic and PCB files
- Firmware: Embedded firmware source code
- Gerber: PCB manufacturing outputs
- Documentation: Project documentation
- Images: PCB design screenshots

## Current Status

PCB design and manufacturing file preparation completed. Firmware development and physical hardware validation are pending.

## Author

Yashwanth H K
