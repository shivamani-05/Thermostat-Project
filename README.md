# 🌡️ ThermoSet Connect
### An IoT-Based Local and Remote Temperature Monitoring, Set-Point Control, and Alert System

---

## 📌 Table of Contents

- Project Overview
- Objectives
- Block daigram
- System Architecture
- Hardware Requirements
- Software Requirements
- Repository Structure
- Features
- Working Principle
- Local Set-Point Configuration
- Remote Set-Point Configuration
- Alert Mechanism
- Build Instructions
- Future Enhancements
- Author

---

## 📌 Project Overview

ThermoSet Connect is an IoT-based temperature monitoring and control system developed using the LPC2148 ARM7 microcontroller.

The system continuously monitors temperature using an LM35 sensor and displays the temperature, current time, date, and set-point value on a 16×2 LCD.

It supports both local and remote set-point configuration. The local set point can be modified using a 4×4 matrix keypad, while remote configuration is achieved through the ThingSpeak cloud platform using an ESP-01 WiFi module.

The configured set point is stored in an external EEPROM, ensuring that the value is retained even after a power cycle.

Whenever the measured temperature exceeds the configured set point, the system activates a buzzer alert and sends an alert notification to the cloud.

---

## 🎯 Objectives

- Continuously monitor temperature using the LM35 sensor.
- Display real-time temperature on the LCD.
- Display current date and time using the onboard RTC.
- Allow local set-point configuration through a matrix keypad.
- Support remote set-point modification through ThingSpeak.
- Store the configured set point in external EEPROM.
- Retain the set-point value after power OFF and restart.
- Generate buzzer alerts when the temperature exceeds the configured limit.
- Upload temperature readings and alert information to the cloud.
- Provide reliable temperature monitoring with local and remote control.

---
## 🏗️ Block Diagram

![ThermoSet Connect System Architecture](./Thermoset%20Connect%20System%20Architecture.png)

## 🏗️ System Architecture

The LPC2148 ARM7 microcontroller acts as the central controller and coordinates all the input and output peripherals.

### 1. LPC2148 ARM7 Microcontroller

- Acts as the main controller of the entire system.
- Reads temperature data from the LM35 sensor through ADC.
- Processes keypad inputs and set-point values.
- Communicates with EEPROM through the I2C protocol.
- Communicates with the ESP-01 WiFi module through UART.
- Controls the LCD and buzzer.

### 2. LM35 Temperature Sensor

- Measures the surrounding temperature.
- Produces an analog voltage proportional to temperature.
- Sends the analog signal to the LPC2148 ADC.
- Allows continuous temperature monitoring.

### 3. 16×2 LCD Display

- Displays the current temperature.
- Displays RTC time and date.
- Displays the configured set-point value.
- Displays menu options and system status.

### 4. 4×4 Matrix Keypad

- Accepts user input.
- Allows local set-point modification.
- Provides menu navigation.
- Supports administrator operations.

### 5. External EEPROM (AT24C256)

- Stores the configured temperature set point.
- Communicates with LPC2148 through I2C.
- Retains stored data even after power OFF.
- Restores the previously configured set point during startup.

### 6. ESP-01 WiFi Module

- Provides wireless connectivity.
- Communicates with LPC2148 through UART.
- Connects the system to the ThingSpeak cloud.
- Uploads temperature and alert information.
- Retrieves remotely configured set-point values.

### 7. Real-Time Clock (RTC)

- Maintains current date and time.
- Provides time information to the controller.
- Supports real-time monitoring.

### 8. Buzzer.

- Generates an audio alert when the temperature exceeds the configured set point.
- Provides a blinking/beeping alert pattern.
- Alerts users about abnormal temperature conditions.

### 9. External Interrupt Switch (EINT0)

- Connected to the external interrupt pin of LPC2148.
- Generates an interrupt when pressed.
- Activates the local configuration menu.
- Allows the administrator to modify system settings.

---

## ⚙️ Hardware Requirements

| Hardware Component | Purpose |
|---|---|
| LPC2148 ARM7 Microcontroller | Main controller |
| LM35 Temperature Sensor | Temperature measurement |
| AT24C256 EEPROM | Non-volatile data storage |
| 4×4 Matrix Keypad | User input |
| 16×2 LCD | Information display |
| ESP-01 WiFi Module | Wireless communication |
| Buzzer | Audio alert |
| Push Button | External interrupt input |
| USB-UART Converter / DB-9 Cable | Serial communication and programming |

---

## 💻 Software Requirements

| Software / Technology | Purpose |
|---|---|
| Keil µVision | Embedded C development |
| Embedded C | Programming language |
| Flash Magic | LPC2148 programming |
| ThingSpeak | IoT cloud platform |
| UART | ESP-01 communication |
| I2C | EEPROM communication |
| ADC | Temperature sensor interfacing |

---

## 📂 Repository Structure

```text
ThermoSet_Connect/
│
├── adc.c
├── adc.h
│
├── clock.h
│
├── cust_lcd.c
├── cust_lcd.h
│
├── delay.c
├── delay.h
│
├── eeprom.c
├── eeprom.h
│
├── esp01.c
├── esp01.h
├── esp01_call.c
│
├── i2c.c
├── i2c.h
│
├── interrupt.c
├── interrupt.h
│
├── keypad.c
├── keypad_defines.h
│
├── lcd.c
├── lcd_defines.h
├── lcd_display.c
│
├── main.c
├── menu.h
│
├── rtc.c
├── rtc.h
│
├── uart.c
├── uart.h
│
└── README.md
```

---

## ✨ Features

- LPC2148 ARM7-based embedded application.
- LM35-based temperature monitoring.
- ADC-based analog temperature measurement.
- Real-Time Clock integration.
- LCD-based temperature and time display.
- Keypad-based local set-point configuration.
- Remote set-point configuration using ThingSpeak.
- ESP-01 WiFi communication.
- I2C-based EEPROM interfacing.
- Non-volatile set-point storage.
- External interrupt-based menu activation.
- Buzzer-based temperature alerts.
- Modular driver implementation.
- Cloud-based temperature monitoring.

---

## 🔄 Working Principle

### 1. System Startup

- Initializes all peripherals such as LCD, UART, ADC, RTC, I2C, keypad, and external interrupt.
- Reads the previously stored set point from EEPROM.
- If EEPROM contains an invalid or uninitialized value, the default set point of 32°C is selected and stored.
- Initializes the ESP-01 WiFi module.
- Connects to the configured WiFi network.

### 2. Temperature Monitoring

- LM35 senses the surrounding temperature.
- The analog output is converted into digital data using the LPC2148 ADC.
- The controller calculates the temperature value.
- The temperature, RTC time, and date are displayed on the LCD.

### 3. Local Set-Point Configuration

- Pressing the external interrupt switch activates the configuration menu.
- The administrator can select the required menu option using the keypad.
- A new set-point value can be entered.
- The updated value is stored in EEPROM.
- The new set point can also be uploaded to ThingSpeak.

### 4. Remote Set-Point Configuration

- ESP-01 connects the controller to the ThingSpeak cloud platform.
- The controller periodically reads the remote set-point value.
- If a new value is available, it updates the current set point.
- The updated value is stored in EEPROM.
- The system continues monitoring temperature using the new set point.

### 5. Temperature Alert

- The controller continuously compares the measured temperature with the configured set point.
- If the measured temperature exceeds the set point, the buzzer generates an alert pattern.
- An alert is uploaded to ThingSpeak when the condition first occurs.
- Repeated cloud alerts are avoided while the same exceeded-temperature condition continues.

---

## ☁️ IoT Cloud Integration – ThingSpeak

ThingSpeak is used for remote monitoring and set-point configuration.

Two separate channels are used:

1. Main Data Channel

| Field | Purpose |
|---|---|
| Field 1 | Temperature |
| Field 2 | Temperature alert |
| Field 3 | Current set-point log |

2. Set-Point Entry Channel

| Field | Purpose |
|---|---|
| Field 1 | Remotely configured set-point value |

Cloud Communication:

- Temperature readings are uploaded periodically.
- Alert information is uploaded when the temperature exceeds the set point.
- Remote set-point values are periodically retrieved.
- Updated set-point values are saved in EEPROM.

---

## ▶️ Build Instructions

1. Install Keil µVision IDE.
2. Create a new project targeting the LPC2148 microcontroller.
3. Add all required C source and header files.
4. Configure the target microcontroller and clock settings.
5. Open `esp01.h` and configure your WiFi credentials.
6. Enter your ThingSpeak API keys and channel details.
7. Configure the required peripheral settings.
8. Build the project and generate the HEX file.
9. Connect the LPC2148 board using the appropriate programming interface.
10. Flash the HEX file using Flash Magic.
11. Power ON the system and verify the LCD, temperature sensor, keypad, and WiFi functionality.

---

## 📈 Future Enhancements

- 📱 Develop a mobile application for remote monitoring.
- 📊 Add graphical temperature history and analytics.
- 🔔 Implement mobile notifications for abnormal temperature conditions.
- 🌐 Support multiple temperature sensors.
- 💾 Add advanced data logging and historical storage.
- 🏭 Extend the system for industrial temperature monitoring.

---

## 👤 Author

Shivamani Sattu

Electronics and Communication Engineering (ECE)

Technologies: Embedded C | ARM7 | LPC2148 | ADC | UART | I2C | EEPROM | RTC | ESP-01 | IoT | ThingSpeak

---

**Thank You!**
