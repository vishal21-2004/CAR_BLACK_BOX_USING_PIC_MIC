Car Black Box Using PIC16F877A

## Overview

Car Black Box is an embedded vehicle monitoring system developed using the PIC16F877A microcontroller and Embedded C. It records important vehicle events, monitors speed, and provides a menu-driven interface for viewing and managing recorded data.

## Features

- Real-time clock using DS1307 RTC.
- Vehicle speed monitoring using ADC.
- Event logging using external EEPROM.
- Stores and displays up to 10 event records.
- View previously recorded events.
- Download event logs through UART using Tera Term.
- Clear stored event logs.
- Set date and time.
- Password-protected access.
- Menu navigation using a digital keypad.
- LCD-based dashboard and user interface.

## Hardware Components

- PIC16F877A Microcontroller
- DS1307 RTC
- External EEPROM
- 16x2 Character LCD
- Digital Keypad
- ADC input for speed monitoring
- UART communication interface

## Software and Tools

- Embedded C
- MPLAB X IDE
- Microchip XC8 Compiler
- Tera Term
- Git and GitHub

## Project Structure

The project is organized into separate source (`.c`) and header (`.h`) files for modular development.

## Applications

- Vehicle event monitoring
- Embedded automotive systems
- Data logging applications

## Author

Vishal Gaikwad

## License

This project is available for educational and learning purposes.
