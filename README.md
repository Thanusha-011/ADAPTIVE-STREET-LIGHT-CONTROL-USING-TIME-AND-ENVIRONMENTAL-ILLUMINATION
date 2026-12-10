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
- ## 3.Hardware Requirements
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
