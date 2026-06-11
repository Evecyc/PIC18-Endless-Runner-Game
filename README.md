# PIC18 Endless Runner Game

This project was developed as a microcontroller course final project. The system simulates an endless runner game where a character runs on a moving track, and the player uses buttons to move the character and avoid obstacles. The project integrates sensor input, servo motor control, timer/interrupt logic, LED output, and seven-segment display output.

This was a team project. My main contribution focused on the system framework, ADC integration, LED control, interrupt/timer logic, and seven-segment display implementation.

---

## Features

- PIC18F4520-based embedded game system
- ADC-based sensor input reading
- CCP/PWM control for servo motor movement
- Timer and interrupt-based game control
- LED output for track or status indication
- Seven-segment display for countdown or game information
- Modular C source code structure

---

## Hardware / Software

**Hardware**

- PIC18F4520 microcontroller
- Servo motor
- IR reflective sensors
- LEDs
- Seven-segment displays
- Push buttons
- Breadboard and supporting circuit components

**Software**

- C
- MPLAB / MPLAB X IDE
- PIC microcontroller toolchain

---

## System Design

The PIC18F4520 serves as the main controller of the game.

Sensor input is read through the ADC module, while the CCP/PWM module is used to control the servo motor. Timer and interrupt logic are used to update the game state, handle player input, and manage countdown timing. LEDs and seven-segment displays are used to show the game track and game information.

The full system architecture, flowchart, circuit diagram, and hardware design are included in `report.pdf` (written in Chinese).

---

## Source Code Structure

```text
src/
├── adc.c / adc.h                     # ADC input handling
├── ccp1.c / ccp1.h                   # CCP/PWM control
├── interrupt_manager.c / .h          # Interrupt handling
├── main.c                            # System initialization and main loop
├── pin_manager.h                     # Pin configuration
├── runner.c / runner.h               # Main game logic
├── setting.c / setting.h             # System and game settings
└── uart.c / uart.h                   # UART communication/debugging
```

---

## How to Build / Run

This project was developed for the PIC18F4520 microcontroller using MPLAB.

General steps:

1. Open the source files in MPLAB or MPLAB X.
2. Configure the target device as PIC18F4520.
3. Compile the C source code.
4. Upload the program to the microcontroller.
5. Connect the hardware components according to the circuit diagram in `report.pdf`.
6. Run the game on the physical hardware setup.

---

## Demo

Demo video: [Demo Link](https://drive.google.com/file/d/1a6SiSDWq7ud3UMii28-gtIvKqS0pgiVW/view?usp=drive_link)
