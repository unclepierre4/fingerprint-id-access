# Wiring

Board: Arduino Uno R3

## Fingerprint sensor (R307 / AS608)
| Sensor | Arduino |
|--------|---------|
| VCC | 5V (check your module's rating) |
| GND | GND |
| TX | D2 |
| RX | D3 |

## RFID reader (RC522)
| RC522 | Arduino |
|-------|---------|
| 3.3V | 3.3V (never 5V) |
| GND | GND |
| SDA (SS) | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D9 |

## 16x2 I2C LCD
| LCD | Arduino |
|-----|---------|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

## Indicators
- Green LED to D6 through a 220 ohm resistor to GND
- Red LED to D7 through a 220 ohm resistor to GND
- Buzzer to D8 and GND

## Notes
- Confirm your fingerprint module's logic level before connecting. Some need a voltage divider on the Uno's TX line.
- The RC522 is a 3.3V device.
