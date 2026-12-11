# ADAPTIVE STREET LIGHT CONTROL USING TIME AND ENVIRONMENTAL ILLUMINATION
## 1. Project Overview
The Adaptive Street Light Control Using Time and Environmental Illumination is an intelligent streetlight automation system developed using the LPC2148 microcontroller. It uses an RTC to maintain time and date, an LDR sensor to detect environmental illumination, and a keypad to configure streetlight ON/OFF timings. Based on the scheduled time and surrounding light intensity, the system automatically switches the streetlights ON or OFF. An LCD displays real-time information and system status, while an EINT0 interrupt activates the menu for user configuration. The main objective is to reduce power consumption, improve energy efficiency, and provide reliable automatic streetlight control.
## 2. Objectives
- To develop an intelligent streetlight control system using the LPC2148 microcontroller.
- To automate streetlight operation based on RTC scheduling and environmental illumination.
- To use an LDR sensor to detect surrounding light intensity.
- To provide user-configurable ON/OFF timings through a keypad.
- To implement an interrupt-driven menu system using EINT0.
- To display real-time clock information and streetlight status on the LCD.
- To reduce unnecessary power consumption and improve energy efficiency.
## 3.Hardware Requirements
| Component | Purpose |
|---|---|
| LPC2148 ARM7 | Main microcontroller |
| LDR Sensor | Detects environmental illumination |
| ADC | Converts analog sensor values into digital values |
| 16×2 LCD | Displays system information |
| Internal RTC | Provides real-time clock information |
| Matrix Keypad | Allows user input and schedule configuration |
| LEDs | Represent streetlight control |
| Power Supply | Provides required power to the system |
| Component | Purpose |
## 4.Software Requirements
- Embedded C
- Keil µVision IDE
- Proteus Design Suite
- ARM7 Microcontroller
## 5.Block Diagram
<img width="1536" height="1024" alt="image" src="https://github.com/user-attachments/assets/f00d891d-9ea2-4d18-b38e-6406479ddf37" />

## 6. Pin Configuration

The following table describes the pin connections between the LPC2148 ARM7 microcontroller and the peripherals used in this project.
| Component | LPC2148 Pin | Function |
|---|---|---|
| LCD Data Pins (D0-D7) | P0.8-P0.15 | 8-bit Data Communication |
| LCD RS | P0.16 | Register Select |
| LCD EN | P0.17 | Enable Control |
| LCD RW | P0.18 | Read/Write Control |
| LDR Sensor | P0.28 (AIN1) | Analog Input |
| Keypad Row 1 | P1.16 | Row Selection |
| Keypad Row 2 | P1.17 | Row Selection |
| Keypad Row 3 | P1.18 | Row Selection |
| Keypad Row 4 | P1.19 | Row Selection |
| Keypad Column 1 | P1.20 | Column Selection |
| Keypad Column 2 | P1.21 | Column Selection |
| Keypad Column 3 | P1.22 | Column Selection |
| Keypad Column 4 | P1.23 | Column Selection |
| LED | P0.4 | Digital Output |
| Interrupt Switch | P0.1 (EINT0) | External Interrupt Input |

**Note:** The LDR sensor is connected to ADC Channel 1 (AIN1) through P0.28 for analog light-intensity measurement. The interrupt switch is connected to EINT0 through P0.1.
## 7. Working Principle
The Adaptive Street Light Control System uses the LPC2148 ARM7 microcontroller to control street lights based on time and environmental illumination. The system uses an internal RTC, LDR sensor, ADC, keypad, interrupt switch and LEDs.
### Working Process
1. **System Initialization:** The LPC2148 microcontroller initializes the LCD, ADC, RTC, keypad, LED and external interrupt.
2. **Time Monitoring:** The internal RTC continuously provides the current time and date to the microcontroller.
3. **Light Detection:** The LDR sensor detects the surrounding environmental light intensity and generates an analog signal.
4. **ADC Conversion:** The ADC converts the analog signal from the LDR sensor into a digital value that can be processed by the LPC2148.
5. **Data Processing:** The microcontroller reads the RTC time and ADC value and evaluates the programmed conditions to determine the street light operation.
6. **Automatic Light Control:** Based on the time and environmental illumination conditions, the microcontroller controls the street light LEDs automatically.
7. **LCD Display:** The 16x2 LCD displays the current time, date, LDR sensor value and light status.
8. **Keypad Operation:** The keypad allows the user to interact with the system and navigate the available menu options.
9. **External Interrupt:** The interrupt switch generates an external interrupt (EINT0), allowing the microcontroller to respond to user input.
### Overall Operation
The system continuously monitors time and surrounding light conditions. The LPC2148 processes the sensor readings and RTC information to provide automatic street light control, helping improve energy efficiency and reduce unnecessary power consumption.
## 8. Features

- **Automatic Street Light Control:** Controls street lights based on environmental illumination and programmed time conditions.
- **Real-Time Clock (RTC):** Maintains and provides the current time and date.
- **LDR-Based Light Detection:** Detects surrounding light intensity using an LDR sensor.
- **ADC Conversion:** Converts the analog LDR sensor signal into digital values for microcontroller processing.
- **LCD Display:** Displays real-time clock information, date, LDR readings and light status.
- **Keypad Interface:** Allows user interaction through a 4×4 matrix keypad.
- **External Interrupt:** Uses EINT0 to respond to external switch input.
- **Microcontroller-Based Control:** Uses the LPC2148 ARM7 microcontroller for processing and controlling the system.
- **Energy Efficiency:** Helps reduce unnecessary street light operation through automatic control.
- **Proteus Simulation:** Supports circuit design and functional testing using Proteus.
## 9. Project Modules

The following table describes the different source files and their functions in the project.
| File | Description |
|---|---|
| `main.c` | Main application and system control |
| `adc_l.c` / `adc_l.h` | ADC configuration and analog-to-digital conversion |
| `adc_defines.h` | ADC-related macro definitions |
| `ldr.c` / `ldr.h` | LDR sensor interfacing and light intensity measurement |
| `rtc.c` / `rtc.h` | Real-Time Clock configuration and operations |
| `lcd_l.c` / `lcd_l.h` | LCD interfacing and display operations |
| `lcd_defines_l.h` | LCD-related macro definitions |
| `kpm_l.c` / `kpm_l.h` | 4x4 matrix keypad interfacing |
| `kpm_defines.h` | Keypad-related macro definitions |
| `int_l.c` / `int_l.h` | External interrupt (EINT0) configuration and handling |
| `menu.c` / `menu.h` | Menu handling and user interaction |
| `switching.c` / `switching.h` | Automatic street light switching control |
| `delay_l.c` / `delay_l.h` | Delay functions |
| `defines_l.h` | Common macro definitions |
| `types.h` | User-defined data type definitions |
| `Startup.s` | Microcontroller startup and initialization code |

## 10. Project Outputs







