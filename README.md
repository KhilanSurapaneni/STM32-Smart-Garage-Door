# STM32 Smart Garage Door

A bare-metal firmware project for an STM32L476xx microcontroller that drives a
stepper-motor-actuated garage door. All peripheral drivers (clocks, GPIO,
UART, DMA, I2C, SPI) are hand-written directly against the register map —
no HAL or LL library is used.

The project is split into two stages that build on each other:

- **`Part_A/`** — Core stepper motor control over a serial (UART) command
  interface.
- **`Part_B_and_C/`** — A full "smart garage door" system: Bluetooth/UART
  remote control, automatic open/close based on ambient temperature, and
  accelerometer-based closed-loop position sensing to know when the door has
  actually finished opening or closing.

## Hardware

- **MCU:** STM32L476xx (80 MHz system clock, driven from the internal
  oscillator via `SysClock`)
- **Stepper motor driver:** 4-phase half-step drive on GPIOC pins 5, 6, 8, 9
- **UART:** USART1 and USART2, used for a Bluetooth serial link and a
  terminal (e.g. Termite) link respectively
- **I2C:** TC74-style digital temperature sensor (default 7-bit address
  `0x48`)
- **SPI:** 3-axis accelerometer, used to sense door position (open/closed)
  from gravity-vector orientation
- **DMA:** Used alongside UART for buffered TX/RX
- **LED:** Onboard LED for status indication

## Part A — Motor + UART Control

Minimal firmware that brings up the system clock, SysTick, motor driver, and
UART2, then reads single-character commands from a terminal:

| Command | Action |
|---|---|
| `C` / `c` | Rotate motor clockwise |
| `W` / `w` | Rotate motor counter-clockwise |

This validates the low-level motor stepping and UART I/O before layering on
the full system in Part B/C.

## Part B & C — Automatic Garage Door

Builds on Part A with:

- **Remote control over UART/Bluetooth** — send `O`/`o` to open, `C`/`c` to
  close, `S`/`s` to stop. Commands issued while the door is mid-travel are
  queued and executed once the current motion finishes.
- **Temperature-based automation** — a rolling average of I2C temperature
  readings triggers the door to open above a hot threshold and close below a
  cold threshold, unless a manual command is currently in control
  (`manualOverride`).
- **Accelerometer-based position sensing** — a rolling average of the
  SPI accelerometer's (x, y, z) readings is compared against expected
  gravity-vector orientations for "fully open" and "fully closed" to decide
  when to stop the motor, instead of relying on open-loop step counting.

State machine summary (`Part_B_and_C/src/main.c`):

```
door_state:  0 = open, 1 = closed
moving:      true while the motor is actively driving the door
manualOverride: set once a motion completes; cleared by a new command
recentCommand:  a command queued while busy, replayed once free
```

## Repository Layout

```
Part_A/
├── src/                 Application + driver source (motor, UART, clocks, ...)
├── RTE/                 Keil RTE component configuration
├── DebugConfig/         Debugger configuration
└── project.uvprojx      Keil uVision5 project file

Part_B_and_C/
├── src/                 Application + driver source (adds DMA, I2C, SPI, LED, accelerometer)
├── UART_printf.c         printf retargeting to UART
├── RTE/                 Keil RTE component configuration
├── DebugConfig/         Debugger configuration
└── project.uvprojx      Keil uVision5 project file
```

## Building

Both `Part_A` and `Part_B_and_C` are Keil MDK-ARM (uVision5) projects
targeting the STM32L476xx (Cortex-M4). Open the respective `project.uvprojx`
in Keil uVision, select "Target 1", and build/flash as usual. Build output
(`Objects/`, `Listings/`) is not checked into the repository — it's
regenerated on build.

## Notes

- Peripheral drivers are written directly against CMSIS register definitions
  (`stm32l476xx.h`) rather than ST's HAL/LL libraries, so the register-level
  configuration for each peripheral (clocks, GPIO alternate functions, I2C/SPI
  timing, DMA channels) is fully visible in the corresponding `.c` file.
- Threshold values (temperature setpoints, accelerometer tolerance bands) are
  tuned for the specific motor/sensor hardware used during development and
  may need recalibration for different hardware.
