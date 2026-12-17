

https://github.com/user-attachments/assets/9315e2e9-aaf4-4498-b45f-f91eb873c735

# Dual-STM32 Distributed Servo Control & Live Telemetry

Two-board distributed servo control system using `NUCLEO-F446RE` (Master) and `NUCLEO-F072RB` (Slave) over `USART1` (`115200 8N1`), with `50 Hz` SG90 PWM output and `USART2` ST-LINK VCP live telemetry (Termite).

## Hardware & Wiring

| Signal | Master (`STM32F446RE`) | Slave (`STM32F072RB`) | Target / Notes |
| :--- | :--- | :--- | :--- |
| Potentiometer | `PA0` (`ADC1_IN0`) | — | WH148 10 kΩ (`0–3.3V`, 12-bit ADC) |
| UART Link | `PA9` (`USART1_TX`) | `PA10` (`USART1_RX`) | `115200 8N1` (`"1500\n"` or `"PWM:1500\n"`) |
| Servo PWM | — | `PA6` (`TIM3_CH1`) | `50 Hz` (`PSC=47`, `ARR=19999`, `500–2500 µs`) |
| PC Telemetry | — | `PA2` (`USART2_TX`) | ST-LINK VCP (`115200 8N1`, Termite) |
| Ground | `GND` | `GND` | Common ground + external 5V servo supply |

## v2 Improvements Over Initial Prototype

- **Master (`master/`):**
  - Increased ADC sampling time to `ADC_SAMPLETIME_84CYCLES` (`3.5 µs` at `24 MHz ADCCLK`) for 10 kΩ potentiometer accuracy.
  - Replaced `sprintf()` + `HAL_Delay(50)` with bounds-checked `snprintf()` and a non-blocking `HAL_GetTick()` 50 ms loop.
  - Added `uint32_t` clamped scaling (`0–4095` → `500–2500 µs`) and HAL init return checks.
- **Slave (`slave/`):**
  - Extracted `Core/Inc/servo_proto.h` and `Core/Src/servo_proto.c` to move `sscanf()` out of `HAL_UART_RxCpltCallback`.
  - ISR only buffers incoming bytes and sets `line_ready` on `\r`/`\n`; `main()` atomically copies and parses via strict `strtol()` + `500–2500 µs` range clamping.
  - Replaced blocking `HAL_Delay(15)` LED blink with non-blocking `HAL_GetTick()` timing while keeping `ORE/NE/FE/PE` recovery in `HAL_UART_ErrorCallback`.

## Repository Structure

- `master/` — `STM32F446RE` CubeIDE project (`POT_SERVO_446RE_MASTER.ioc`, `Core/Src/main.c`)
- `slave/` — `STM32F072RB` CubeIDE project (`POT_SERVO_072RB_SLAVE.ioc`, `Core/Src/main.c`, `Core/Src/servo_proto.c`, `Core/Inc/servo_proto.h`)

## Verification Status

- **v1 Hardware Demo:** Verified on `NUCLEO-F446RE` + `NUCLEO-F072RB` + WH148 10 kΩ + SG90 + Termite (`115200 8N1`).
- **v2 Build Check:** Full compile & link verified for both targets with `arm-none-eabi-gcc` (`-Wall -Wextra -Werror`, 0 warnings):
  - Master (`STM32F446RE`): `text=8920`, `data=92`, `bss=2076`
  - Slave (`STM32F072RB`): `text=12088`, `data=92`, `bss=2380`
- **v2 Hardware Re-test:** Pending on physical Nucleo boards after v2 refactor.
