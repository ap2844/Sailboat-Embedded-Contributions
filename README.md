# Sailboat Embedded Systems Contributions

Personal contributions to an autonomous robotic sailboat project under Professor Andy Ruina.

This work focuses on embedded firmware and communication for controlling sail and rudder actuators using ESP32 and Raspberry Pi Pico 2 W.

## Overview

The system enables wireless control of multiple servos over Classic Bluetooth SPP. It supports both radio control input (FlySky iBUS) and potentiometer-based testing.

An ESP32 acts as the client, sending actuator commands, while the Pico 2 W acts as the server and drives the servos.

## Features

- Bluetooth-based servo control using ESP32 and Pico 2 W
- Support for iBUS (radio receiver) and potentiometer inputs
- Multi-servo control with real-time updates
- Dead-band filtering to reduce jitter
- Fail-safe behavior on communication loss

## Hardware

- ESP32
- Raspberry Pi Pico 2 W
- 4 × servo motors
- FlySky FS-i6X + FS-iA10B receiver (iBUS mode)
- Potentiometers (for testing)
- 5 V BEC power supply

## My Contribution

- Implemented ESP32 client for reading iBUS and analog inputs
- Developed Bluetooth communication over SPP
- Implemented Pico-based servo control server
- Added filtering and fail-safe logic for stable operation

## Note

This repository contains only my embedded systems contributions and is not the complete sailboat system.
