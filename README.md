# 301 Darts Scorer: STM32 Build Runner

An interactive, single-file bring-up guide for an adapter-powered breadboard darts scorer: an
STM32F103C8T6 Blue Pill, two HT16K33 seven-segment backpacks on I2C1, two eight-MAX7219 LED
matrix boards on SPI2 behind a 74HCT541 buffer, a 2004 LCD with an I2C backpack on I2C2, a
16-key keypad module with LED lighting, an RGB status LED, a passive buzzer, and PWM audio to a
3.5 mm line-out jack. It scores 301 or 501 for one to four players.

### ▶ [Open the build runner](https://buttonoperator.github.io/301-darts-scorer-stm32-runner/)

One HTML file, no dependencies at run time. Clone the repo and open [`index.html`](index.html)
directly to use it at the bench without a network.

---

## What the page does

- Walks 31 steps in ten stages, one subsystem at a time. Each stage ends in a measured pass
  criterion before the next subsystem is connected.
- Lights the pins for the current step on a pin map of every part. Selecting a pin traces
  its net across all parts.
- Shows a system diagram with the current stage highlighted and each block's supply rail.
- Shows the firmware for each step, with a copy button.
- Grades the 5 V bus and Blue Pill 3.3 pin readings against a 5 % tolerance.
- Saves progress in the browser.

| Stage | Subsystem | Pass criterion |
|---|---|---|
| 1 | Power | 5 V bus 4.75 to 5.25 V, Blue Pill 3.3 pin 3.14 to 3.47 V |
| 2 | MCU core | PC13 blinks at 1 Hz, breakpoint halts |
| 3 | I2C displays | Scan finds 0x70 and 0x71, all segments light, display current recorded |
| 4 | LED matrix | Both boards light at the intensity cap, current per board recorded |
| 5 | LCD | I2C2 scan finds the backpack, stable text on four rows |
| 6 | Keypad and lighting | 16 of 16 keys, one event per press |
| 7 | Buttons and pot | Active-low read, ADC sweeps 0 to 4095 |
| 8 | Status | Three LED colors, three buzzer tones |
| 9 | Audio | Clean tone into a powered speaker on the jack |
| 10 | Integration | Rails in tolerance under full load, total current well below the 3 A fuse |

## Status

| Item | State |
|---|---|
| MCU core (flash, blink, SWD debug) | Verified on hardware, 2026-10-11 |
| LCD backlight | Verified on hardware, 2026-11-14. Onboard 101 ohm resistor, about 22 mA |
| All other stages | Not yet verified |
| Firmware in `firmware/` | Syntax-checked on a host compiler against a stub HAL header. Not yet built with ARM GCC or run on hardware, except the blink and I2C scan logic |
| Blue Pill header order | Read from the silkscreen, 2026-11-14 |
| Matrix, LCD backpack and keypad header orders | Usual conventions assumed. Not confirmed against the parts in hand (measurement sheet rows 37, 45, 52 to 54) |
| Hardware revision | 2026-12-12: MAX7219 matrices added, 2004 I2C LCD replaces the LCD1602, keypad module replaces the membrane keypad, line-out jack replaces the PAM8403 and speaker, 5 V adapter replaces USB power, AMS1117 removed |

The page lists the remaining open items in its last drawer.

## Power

A Mean Well GST25U05-P1J adapter (5 V, 4 A) feeds a panel jack (decision of 2026-12-12).

- 5 V bus: jack centre pin through F1, a Bourns MF-R300 (3 A hold), to two chains of Wago
  connectors (5 V and GND), with 1000 uF at the entry and at matrix board 2.
- The matrix boards take their own wire pairs from the Wagos. Everything else shares one pair
  to the breadboard.
- The Blue Pill is powered through its 5V pin. Its regulator is the only 3.3 V source and feeds
  the MCU, the display VIO pins and the brightness pot. There is no AMS1117.
- The Blue Pill USB port stays unplugged while the adapter is on.
- Firmware caps the MAX7219 intensity at 0x03; at full intensity the 16 chips could draw about 5.3 A.

## Repository layout

| Path | Contents |
|---|---|
| [`index.html`](index.html) | The committed single-file page |
| [`WIRING.md`](WIRING.md) | Plain-text pin map and wiring sheet |
| [`firmware/`](firmware/) | Bring-up drivers (`.c`, `.h`) for the STM32F1 HAL |
| [`firmware/steps/`](firmware/steps/) | One `main.c` test snippet per stage |
| [`src/template.html`](src/template.html) | Page source without the inlined firmware |
| [`build.py`](build.py) | Inlines `firmware/` into the template and runs checks |

## Firmware

The drivers assume a CubeMX-generated CMake project for the STM32F103C8T6 at 72 MHz, with
the peripheral handles `hi2c1`, `hi2c2`, `hspi2`, `htim3`, `htim4` and `hadc1`. CubeMX settings are listed on
the page and in [`WIRING.md`](WIRING.md).

| File | Purpose |
|---|---|
| `board.h`, `board.c` | Pin names from the pin map, microsecond busy-wait |
| `ht16k33.h`, `ht16k33.c` | Seven-segment backpack driver on I2C1 |
| `lcd2004.h`, `lcd2004.c` | HD44780 20x4 driver through a PCF8574 I2C backpack on I2C2 |
| `max7219.h`, `max7219.c` | Two eight-MAX7219 chains on SPI2 with software chip selects and an intensity cap |
| `keypad.h`, `keypad.c` | Matrix scan with a 300 ms event lockout |
| `inputs.h`, `inputs.c` | Undo and New Game buttons, ADC read, brightness pot |
| `status.h`, `status.c` | RGB LED, buzzer tones on TIM3 |
| `audio.h`, `audio.c` | Sine tone through a 64 kHz PWM carrier on TIM4 to the line-out jack, with a volume cap |

Application code goes only between `USER CODE BEGIN` and `USER CODE END` markers or in
separate source files, so CubeMX regeneration never overwrites it.

## Rebuilding

```bash
python build.py
```

Requires Python 3 and nothing else. The build inlines every file under `firmware/` into
`src/template.html`, checks that each step's code files exist and that the step count and
pin table are consistent, and writes `index.html`.

## License

MIT. See [LICENSE](LICENSE).
