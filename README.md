
# ATmega32 Drivers

A layered driver library and a basic RTOS kernel for the **ATmega32** (AVR) microcontroller, written in C and developed with **IAR Embedded Workbench**.

Each module was developed on its own feature branch and merged into `Develop` through Git, following a Git Flow-style workflow.

## 🧱 Architecture

```
Application
    │
 Service / Libraries   (PWM service, Map library)
    │
   HAL                 (external devices: LEDs, LCD, keypad, sensors, motors ...)
    │
   MCAL                (on-chip peripherals: DIO, ADC, Timers, SPI, TWI, USART ...)
    │
 ATmega32 hardware

 RTOS kernel           (built on top of MCAL timer/interrupt support)
```

## 📦 Modules

### MCAL (on-chip peripherals)

| Module | Description |
|--------|-------------|
| PORT | Pin direction and mode configuration |
| DIO | Digital input/output |
| GIE | Global interrupt enable control |
| EXTI | External interrupts |
| ADC | Analog-to-digital converter (with chain functions, sync and timeout handling) |
| Timer | Timer/Counter driver |
| WDT | Watchdog timer |
| SPI | Serial Peripheral Interface |
| TWI | Two-Wire Interface (I2C) |
| USART | Serial communication |

### HAL (external devices)

| Module | Description |
|--------|-------------|
| LED | LED driver |
| SSD | Seven-segment display |
| Button | Push-button driver |
| KPD | Keypad |
| CLCD | Character LCD |
| DC Motor | DC motor control |
| Stepper Motor | Stepper motor control |
| LM35 | Temperature sensor |
| LDR | Light-dependent resistor |
| Ultrasonic | Ultrasonic distance sensor |

### Services and libraries

| Module | Description |
|--------|-------------|
| PWM Service | PWM generation service |
| Map Lib | Value range mapping utility |

### RTOS

A basic RTOS kernel for the ATmega32, with its own MCAL support layer.

## 🛠️ Tools and Environment

- **MCU:** ATmega32
- **IDE / Compiler:** IAR Embedded Workbench for AVR [version]
- **Clock:** [e.g. 8 MHz internal / 16 MHz external]
- **Language:** C

## 🚀 Getting Started

1. Clone the repository:
   ```
   git clone https://github.com/OmarAli2025/Atmega-32-Drivers.git
   ```
2. Open the project in IAR Embedded Workbench for AVR.
3. Select the ATmega32 device and set the clock frequency to match your hardware.
4. Include the headers of the modules you need and build.

## 🌿 Branching

- `main`: stable, merged releases
- `Develop`: integration branch
- One feature branch per module (for example `SPI`, `Timer`, `USART`), merged into `Develop`

## 📫 Author

**Omar**

- Email: omarali.egypt50@gmail.com
- LinkedIn: [linkedin.com/in/omar-ali-7b0838224](https://www.linkedin.com/in/omar-ali-7b0838224/)
