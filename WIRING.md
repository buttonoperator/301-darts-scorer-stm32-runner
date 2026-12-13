# 301 Darts Scorer: Wiring Sheet

STM32F103C8T6 Blue Pill breadboard prototype. Pin assignments are pin map v2, 2026-12-12.
Logic is 3.3 V. Power is a 5 V 4 A adapter. The matrices, LCD, 74HCT541, display LED supply and
keypad lighting run from 5 V. The only 3.3 V source is the Blue Pill regulator.

Verification state: PA13, PA14 and PC13 are verified on hardware. Every other connection is
unverified until its bring-up step passes. The Blue Pill header order was read from the
silkscreen on 2026-11-14. The matrix input header and LCD backpack header orders were read
from the parts on 2026-12-13 (measurement sheet rows 37, 45). The keypad order is from the
seller schematic (row 53).

Designators follow the Altium schematic of 2026-12-12 and Module Pin Tables v4 addendum A.

## 1. Power

Mean Well GST25U05-P1J adapter (5 V, 4 A, 2.1 x 5.5 mm plug, centre positive) into a Tensility
54-00151 panel jack. Two buses of three Wago 221-413 connectors each, linked in a chain.

| From | To | Notes |
|---|---|---|
| Jack centre pin | F1 pin 1 | F1 is a Bourns MF-R300, 3 A hold, 6 A trip. +5 V lead only |
| F1 pin 2 | Wago 5V-A | Start of the 5 V bus (net +5V) |
| Jack sleeve | Wago GND-A | Start of the GND bus |
| C4 + / - (1000 uF 16 V, Nichicon UVR1C102MPD) | 5V-A / GND-A | Bulk capacitor at the entry |
| 5V-B / GND-B | Matrix board 1 VCC / GND | Own wire pair |
| 5V-C / GND-C | Matrix board 2 VCC / GND | Own wire pair, second 1000 uF across VCC and GND at the board |
| 5V-C / GND-C | Breadboard 5 V and GND rails | One wire pair |
| Breadboard 5 V rail | Blue Pill 5V pin | The Blue Pill regulator makes 3.3 V for the MCU |
| Blue Pill 3.3 pin | Display VIO (both), RV1 | The only 3.3 V source (net BP_3V3) |

The Blue Pill USB port stays unplugged while the adapter is on: on most Blue Pills the 5V pin
connects straight to USB VBUS. The ST-Link 3.3 V pin stays open.

| Rail | Loads |
|---|---|
| 5 V bus, direct from the Wagos | Matrix boards MX1 and MX2 |
| 5 V, breadboard rail | Blue Pill 5V pin, 2004 LCD backpack, 74HCT541, display VIN (both), keypad LEDs |
| Blue Pill 3.3 pin | Display VIO (both), brightness pot |
| MCU pins | RGB LED, buzzer, audio PWM |

Matrix current: each MAX7219 draws about 330 mA with every LED on at full intensity, so the
16 chips could pull about 5.3 A. Firmware caps the intensity at 0x03 (MX_INTENSITY_CAP), about
1.2 A worst case. Raise it only after measuring (measurement sheet row 43).

## 2. MCU pin assignments

| Pin | Function | CubeMX mode | Configuration |
|---|---|---|---|
| PA0 | Brightness pot wiper | ADC1_IN0 | Analog |
| PA1, PA2, PA3 | Spare | None | Unused |
| PA4 | Keypad row 1 | GPIO_Output | Push-pull, idle high |
| PA5 | Keypad row 2 | GPIO_Output | Push-pull, idle high |
| PA6 | Passive buzzer | TIM3_CH1 | PWM |
| PA7 | Keypad row 3 | GPIO_Output | Push-pull, idle high |
| PA8 | RGB LED red | GPIO_Output | |
| PA9 | RGB LED green | GPIO_Output | |
| PA10 | RGB LED blue | GPIO_Output | |
| PA11, PA12 | USB D-, D+ (reserved) | | Needs a VBUS diode before use |
| PA13 | SWDIO | SYS | Debug = Serial Wire |
| PA14 | SWCLK | SYS | Debug = Serial Wire |
| PA15 | Keypad row 4 | GPIO_Output | Requires JTAG released |
| PB0 | Keypad column 1 | GPIO_Input | Pull-up |
| PB1 | Keypad column 2 | GPIO_Input | Pull-up |
| PB3 | Keypad column 3 | GPIO_Input | Pull-up, requires JTAG released |
| PB4 | Keypad column 4 | GPIO_Input | Pull-up, requires JTAG released |
| PB5 | Undo button | GPIO_Input | Pull-up, active low |
| PB6 | HT16K33 SCL | I2C1_SCL | 100 kHz |
| PB7 | HT16K33 SDA | I2C1_SDA | 100 kHz |
| PB8 | Audio PWM to the line-out jack | TIM4_CH3 | PWM |
| PB9 | New Game button | GPIO_Input | Pull-up, active low |
| PB10 | LCD backpack SCL | I2C2_SCL | 100 kHz. 5 V tolerant |
| PB11 | LCD backpack SDA | I2C2_SDA | 100 kHz. 5 V tolerant |
| PB12 | Matrix board 1 CS, via 74HCT541 | GPIO_Output | Push-pull, initial high |
| PB13 | Matrix CLK, via 74HCT541 | SPI2_SCK | Transmit-only master |
| PB14 | Matrix board 2 CS, via 74HCT541 | GPIO_Output | Push-pull, initial high |
| PB15 | Matrix DIN, via 74HCT541 | SPI2_MOSI | Transmit-only master |
| PC13 | Onboard LED | GPIO_Output | Active low |

Unavailable: PB2 (BOOT1), PC14 and PC15 (32.768 kHz crystal), PD0 and PD1 (HSE crystal).

## 3. CubeMX settings

| Block | Setting |
|---|---|
| SYS | Debug = Serial Wire. Never No Debug |
| RCC | HSE crystal 8 MHz, PLL x9, SYSCLK 72 MHz, APB1 /2 |
| I2C1 | PB6, PB7, standard mode, 100 kHz (seven-segment displays) |
| I2C2 | PB10, PB11, standard mode, 100 kHz (2004 LCD backpack) |
| SPI2 | Transmit Only Master, 8-bit, MSB first, CPOL low, CPHA first edge, NSS software, prescaler /32 |
| GPIO | PB12, PB14 outputs, initial level high (matrix chip selects) |
| ADC1 | IN0, prescaler /6, one conversion, scan mode off |
| TIM3 | CH1 PWM Generation, prescaler 71 |
| TIM4 | CH3 PWM Generation, prescaler 0, global interrupt enabled |
| Project | Toolchain CMake |

## 4. I2C displays (I2C1)

Two Adafruit 1.2 in 4-digit seven-segment backpacks (HT16K33). Display 1 at 0x70. Display 2
at 0x71 with the A0 jumper bridged. Pull-ups are on the backpacks.

| Backpack pin | Connects to |
|---|---|
| VIN | 5 V rail (LED supply) |
| VIO | Blue Pill 3.3 pin (logic level; sets the I2C pull-up voltage. Never 5 V) |
| GND | GND rail |
| SDA | PB7 |
| SCL | PB6 |

## 5. LED matrix boards through the 74HCT541 (SPI2)

Two PMD Way Eight MAX7219 8x8 boards (SKU 31587219). MAX7219 logic high is 3.5 V minimum at a
5 V supply, so every line is buffered to 5 V. Clock and data drive both boards in parallel; each
board has its own chip select.

| Signal | MCU pin | 74HCT541 input | 74HCT541 output | Matrix pin |
|---|---|---|---|---|
| CLK | PB13 | A1, pin 2 | Y1, pin 18 | MX1 CLK and MX2 CLK |
| DIN | PB15 | A2, pin 3 | Y2, pin 17 | MX1 DIN and MX2 DIN |
| CS1 | PB12 | A3, pin 4 | Y3, pin 16 | MX1 CS |
| CS2 | PB14 | A4, pin 5 | Y4, pin 15 | MX2 CS |

| Part | Pin | Connects to |
|---|---|---|
| 74HCT541 | 20 (VCC) | 5 V rail. C3 (0.1 uF) from pin 20 to GND at the pin |
| 74HCT541 | 10 (GND), 1 (OE1), 19 (OE2), 6, 7, 8, 9 (A5 to A8) | GND rail |
| 74HCT541 | 11 to 14 (Y5 to Y8) | Open |
| MX1, MX2 input header | VCC, GND, DIN, CS, CLK (usual order, confirm row 37) | See the tables above and section 1 |

The buffer must be the HCT family. A 74HC541 at 5 V does not read 3.3 V as a guaranteed high.

## 6. 2004 LCD (I2C2)

PCF8574 backpack. The backpack pulls SDA and SCL to 5 V, which is why it has its own bus.
Address usually 0x27 (PCF8574T) or 0x3F (PCF8574AT); set LCD_I2C_ADDR from the scan.

| Backpack pin (usual order, confirm row 45) | Connects to |
|---|---|
| GND | GND rail |
| VCC | 5 V rail |
| SDA | PB11 |
| SCL | PB10 |

The contrast pot is on the backpack.

## 7. Keypad and lighting

PMD Way 16 Key Keypad Module, 10-pin header, numbered 1 to 10 from the left with the keys
facing you. Order from the seller schematic. Key 1 closing pins 2 and 6 confirmed on the module (2026-12-13).

| Keypad pin | Line | MCU pin |
|---|---|---|
| 1 | NC | none |
| 2, 3, 4, 5 | COL1, COL2, COL3, COL4 | PB0, PB1, PB3, PB4 |
| 6, 7, 8, 9 | ROW1, ROW2, ROW3, ROW4 | PA4, PA5, PA7, PA15 |
| 10 | NC | none |

All eight lines are GPIO, so a different order is a firmware change.

Lighting: four LEDs (D2 to D5), each with its own series resistor (R7 to R10) from the 5 V
rail to the anode, cathode to GND. Always on. White LEDs with 220 ohm, about 8 to 9 mA per LED.

## 8. Buttons, pot, status

| Part | Connection |
|---|---|
| SW1 Undo | PB5 to GND |
| SW2 New Game | PB9 to GND |
| RV1 brightness pot | Ends to the Blue Pill 3.3 pin and GND, wiper to PA0 |
| D1 RGB LED, common cathode | PA8, PA9, PA10 through R1, R2, R3 (220 to 330 ohm) to the anodes. Cathode to GND |
| BZ1 passive buzzer | + to PA6, - to GND |

## 9. Audio, line out

| From | To |
|---|---|
| PB8 | R4 (1 kohm) pin 1 |
| R4 pin 2 | Filtered node. C1 (0.1 uF, KEMET C320C104K5R5TA) from this node to GND |
| Filtered node | C2 (1 uF, KEMET C330C105K5R5TA) pin 1 |
| C2 pin 2 | R5 pin 1 and R6 pin 1 (10 kohm each) |
| R5 pin 2 | J4 tip (pin 2) |
| R6 pin 2 | J4 ring (pin 3) |
| J4 sleeve (pin 1) | GND rail |

J4 is a Same Sky SJ1-3524N 3.5 mm stereo jack (pins 1 sleeve, 2 tip, 3 ring, 10 tip switch,
unused). Line level for a powered speaker. The PAM8403 and the speaker are removed.

## 10. Debug

| ST-Link | Blue Pill SWD header |
|---|---|
| SWDIO | SWDIO (PA13) |
| SWCLK | SWCLK (PA14) |
| GND | GND |
| 3.3 V | Open. The adapter powers the board |
