# STM32F401RE – Bare-Metal Smart Door Lock

A smart door lock system developed using the **STM32 Nucleo-F401RE** development board with direct register-level programming in C.

This project demonstrates low-level STM32 peripheral driver development without relying on STM32 HAL, LL libraries, or STM32CubeIDE-generated code.

## Hardware Platform

- **Microcontroller:** STM32F401RET6
- **Architecture:** ARM Cortex-M4
- **Development Board:** NUCLEO-F401RE
- **Clock Frequency:** Up to 84 MHz
- **Compiler:** ARM GCC (`arm-none-eabi-gcc`)
- **Development Environment:** VS Code
- **Programming Approach:** Bare-Metal / Direct Register Access

## Project Overview

The system implements an electronic door lock where a serial terminal acts as the keypad and the onboard LED represents the door lock status.

Users can enter a PIN through UART to unlock the door. An onboard push button provides an exit mechanism, while a timer-based lockout mechanism protects against repeated incorrect PIN attempts.

## Hardware Pin Configuration

| Peripheral | STM32 Pin | Function |
|---|---|---|
| Onboard LED (LD2) | PA5 | Door lock indicator |
| User Button (B1) | PC13 | Exit / Door unlock |
| USART2 TX | PA2 | UART transmission |
| USART2 RX | PA3 | UART reception |

## Functional Requirements

- Default PIN: `2580`
- Accept PINs containing 4–8 digits.
- Mask entered digits with `*` in the terminal.
- Support backspace and Enter.
- Unlock the door for 5 seconds after successful authentication.
- Allow three incorrect attempts.
- Trigger a 30-second lockout after three consecutive failures.
- Blink the LED rapidly during lockout.
- Display the remaining lockout time every 5 seconds.
- Allow emergency exit through the onboard push button, even during lockout.
- Support changing the PIN after verifying the existing PIN.
- Implement non-blocking operation so multiple peripherals remain responsive.

## Driver Architecture

The firmware follows a modular driver architecture.

```text
SMART_DOOR_LOCK/
│
├── Inc/
│   ├── gpio.h
│   ├── uart.h
│   ├── systick.h
│   ├── led.h
│   ├── button.h
│   └── door_lock.h
│
├── Src/
│   ├── gpio.c
│   ├── uart.c
│   ├── systick.c
│   ├── led.c
│   ├── button.c
│   ├── door_lock.c
│   └── main.c
│
├── Startup/
│   └── startup_stm32f401xe.s
│
├── Linker/
│   └── STM32F401RETx_FLASH.ld
│
└── Makefile
```

## Low-Level Peripheral Configuration

| Peripheral | Purpose |
|---|---|
| RCC | Peripheral clock enable |
| GPIO | LED and push-button configuration |
| USART2 | Serial communication |
| SysTick | Millisecond system timebase |
| NVIC | Interrupt management |

All peripheral configurations are implemented through direct memory-mapped register access.

## Software Requirements

- ARM GNU Toolchain
- GNU Make
- OpenOCD
- ST-LINK USB driver / tools
- VS Code
- picocom

## Build and Flash

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/STM32-BareMetal-Smart-Door-Lock.git

cd STM32-BareMetal-Smart-Door-Lock
```

Build:

```bash
make
```

Flash using OpenOCD:

```bash
openocd -f interface/stlink.cfg \
        -f target/stm32f4x.cfg \
        -c "program build/firmware.elf verify reset exit"
```

Open the UART terminal:

```bash
picocom -b 115200 /dev/ttyACM0
```

## Design Principles

- Direct register-level peripheral programming.
- Modular and reusable driver development.
- Separation of application and hardware abstraction.
- Non-blocking timing and event handling.
- Interrupt-driven peripheral communication where appropriate.
- State-machine-based application logic.

## Project Objective

To understand and implement STM32 peripheral drivers from the hardware register level while developing a functional embedded security application.

**Focus:** Embedded C | ARM Cortex-M4 | Bare-Metal Firmware | STM32 Driver Development | UART | GPIO | Timers | Interrupts

---

*Developed as part of an STM32 Low-Level Driver Development Hackathon.*
