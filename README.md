# 🔥 FireSentinel – IoT-Based Fire Alert and Emergency Communication System

## 📌 Project Overview

FireSentinel is an Arduino-based emergency communication system designed to support fire safety applications.

The project uses an Arduino UNO and a SIM800C GSM module to manage emergency contacts, send SMS notifications and initiate emergency calls.

The current implementation focuses on GSM communication, contact management and message broadcasting. Fire-sensor integration is planned as a future enhancement.

## 🎯 Objectives

- Develop a GSM-based emergency communication system.
- Enable remote management of emergency contacts through SMS commands.
- Store up to five emergency contact numbers using EEPROM.
- Forward incoming authorised messages to saved contacts.
- Initiate calls to individual contacts or all saved contacts.

## 🛠️ Hardware Components

- Arduino UNO
- SIM800C GSM Module
- GSM SIM Card
- GSM Antenna
- External power supply for the GSM module
- Jumper wires

## 💻 Technologies and Libraries

- Embedded C/C++
- Arduino IDE
- SoftwareSerial Library
- EEPROM Library
- GSM AT Commands

## ⚙️ Working Principle

1. The Arduino UNO communicates with the SIM800C GSM module using serial communication.
2. The system receives SMS messages from an authorised administrator.
3. The sender's number is checked before processing the message.
4. Based on the received command, the system can save, update, delete or swap emergency contacts.
5. Contact numbers are stored in the Arduino's EEPROM, allowing them to remain saved after power is disconnected.
6. The system can forward ordinary messages to all saved contacts.
7. It can also initiate calls to an individual contact or all saved contacts.

## ✨ Key Features

- **Admin Authentication:** Processes SMS commands only from the configured administrator number.
- **Contact Management:** Stores and manages up to five emergency contact numbers.
- **EEPROM Storage:** Retains saved contact numbers even after restarting the Arduino.
- **SMS Broadcasting:** Forwards ordinary incoming messages to all valid saved contacts.
- **Emergency Calling:** Supports individual and sequential calls to saved contacts.
- **Remote Control:** Allows contact management through SMS commands.

## 📩 Supported SMS Commands

| Command | Function |
|---|---|
| `SETNUM1,+91XXXXXXXXXX` | Save contact 1 |
| `UPDATENUM1,+91XXXXXXXXXX` | Update contact 1 |
| `READNUM` | Read saved contacts |
| `DELETENUM1` | Delete contact 1 |
| `SWAP,1,5` | Swap two contacts |
| `CALL,1` | Call contact 1 |
| `CALL,ALL` | Call all saved contacts |
| `HELP` | Display command instructions |

Commands for contacts 2–5 follow the same format.

Any other SMS text received from the authorised administrator is treated as a message and forwarded to the saved contacts.

## 🔌 Basic GSM Communication Connections

| Arduino UNO | SIM800C |
|---|---|
| D10 (RX) | TX |
| D11 (TX) | RX |
| GND | GND |

**Important:** Use a suitable logic-level interface for the Arduino TX signal if required by your GSM board. Power the SIM800C using an appropriate external supply according to its board specifications. Do not power it directly from the Arduino 5V pin.

## 🚀 Future Improvements

- Integrate a fire detection sensor.
- Add automatic fire-triggered SMS alerts and emergency calls.
- Implement GSM network registration and signal monitoring.
- Improve SMS delivery failure handling.
- Add temperature monitoring.
- Develop an IoT monitoring dashboard.
- Improve command validation and system reliability.

## 📚 Learning Outcomes

Through this project, I explored:

- Arduino programming and embedded systems.
- Serial communication between microcontrollers and GSM modules.
- GSM AT commands.
- EEPROM-based data storage.
- SMS parsing and command handling.
- Hardware integration and troubleshooting.

## 👩‍💻 Author

Ananya

Developed as an IoT and Embedded Systems learning project.


Note: This is an educational prototype and is not a certified fire safety or life-critical emergency system.
