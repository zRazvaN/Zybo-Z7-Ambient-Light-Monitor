# Environmental Monitoring System (Zybo Z7-20)

This project implements a hardware-software system for monitoring ambient light levels using the Zybo Z7-20 FPGA board. The system interfaces with a Pmod ALS sensor via SPI and targets data transmission over Wi-Fi using a Pmod ESP32 module.

## Project Overview
The main goal was to utilize the Zynq-7000 SoC capabilities to bridge hardware sensors with IoT connectivity.
* Data Acquisition: Reads light intensity from a Pmod ALS sensor using the SPI protocol routed through EMIO pins.
* Processing: An ARM Cortex-A9 processor (Zynq PS) handles data formatting and communication logic.
* Connectivity: Attempts to transmit data via UART using AT Commands to an ESP32 Wi-Fi module (Web Server implementation).

## Hardware & Technologies
* Development Board: Digilent Zybo Z7-20 (Xilinx Zynq-7000 SoC)
* Sensor: Pmod ALS (Ambient Light Sensor) - Interface: SPI
* Communication: Pmod ESP32 (Wi-Fi) - Interface: UART
* IDE (Hardware): Xilinx Vivado 2024.1
* IDE (Software): Xilinx Vitis Unified IDE

## Pinout & Connections
The project uses the Zynq EMIO interface to map internal peripherals to external Pmod ports.

### Pmod ALS (Light Sensor) - Port JA
| Signal | Protocol Pin | Zybo Pin (XDC) |
| :--- | :--- | :--- |
| CS | Chip Select | N15 |
| MOSI | Data In | L14 |
| MISO | Data Out | K16 |
| SCK | Clock | K14 |

### Pmod ESP32 (Wi-Fi) - Port JB
| Signal | Protocol Pin | Zybo Pin (XDC) |
| :--- | :--- | :--- |
| RX | Receive | W8 |
| TX | Transmit | U7 |

Note: All IO standards are set to LVCMOS33 (3.3V).

## Software Implementation
The software is written in C and runs on the Zynq ARM processor.
1. SPI Driver: Configured in Master Mode using xspips.h. Manually controls the Slave Select signal and uses a prescaler to match sensor frequency.
2. Data Processing: Shifts the received 16-bit data to extract the valid 8-bit light intensity value.
3. ESP32 Driver: Sends AT commands via UART (zuartps.h) to configure the module as an Access Point and start a TCP Server on port 80.

## Current Status
* Sensor Integration: Fully functional. The system accurately reads light values (0-255) and responds to changes in real-time.
* Wi-Fi / IoT: Work in Progress. The code contains the logic for the Web Server and HTTP response generation. However, the wireless transmission is currently unstable during the integration phase. The repository includes the intended implementation for the AT Command sequence.

## How to Run
1. Hardware Setup: Connect Pmod ALS to Port JA and Pmod ESP32 to Port JB on the Zybo board.
2. Vivado: Open the project, generate the bitstream, and export the hardware (XSA).
3. Vitis: Import the hardware platform and the C source code provided in src/.
4. Run: Program the FPGA and launch the application. Use a serial terminal (e.g., HTerm) at 115200 baud to view debug logs.
