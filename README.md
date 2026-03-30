# TFT_eSPI 3.5" ILI9488 Parallel 8-bit Touchscreen for ESP32-S3

A high-performance implementation for 3.5" TFT Parallel (8-bit) displays with **shared resistive touch pins** on the ESP32-S3. This project uses the `TFT_eSPI` (Bodmer) library with manual port pin restoration to allow both display driving and touch sensing on the same data/control bus.

## 🚀 Features
- **Parallel 8-bit Bus**: High speed rendering using ESP32-S3 LCD peripheral optimization.
- **Shared Pin Touch**: Custom implementation to switch between display writes and analog touch sensing.
- **10-bit ADC Calibration**: Calibrated to match standard Arduino Uno touch sensitivity values for easier migration.

## 🛠 Hardware Configuration (ESP32-S3)

### Display Bus
| TFT Pin | ESP32-S3 GPIO | Note |
| :--- | :--- | :--- |
| **WR** | 15 | LCD Write Strobe |
| **RD** | 14 | LCD Read Strobe |
| **RS/DC**| 16 | Data/Command Register Select |
| **CS** | 17 | Chip Select |
| **RST** | 48 | Hardware Reset |
| **D0 - D7** | 1 - 8 | 8-bit Data Bus |

### Touchscreen (Multiplexed)
Based on your resistive touch foil layout, the pins are shared as follows:
- **XP** (X-Plus) -> **GPIO 7** (D6)
- **XM** (X-Minus) -> **GPIO 16** (RS/DC)
- **YP** (Y-Plus) -> **GPIO 15** (WR)
- **YM** (Y-Minus) -> **GPIO 8** (D7)

## 📦 Dependencies
- `bodmer/TFT_eSPI`
- `adafruit/Adafruit TouchScreen`

## ⚙️ Calibration Values
```cpp
const int TS_MINX = 120, TS_MAXX = 950;
const int TS_MINY = 140, TS_MAXY = 940;
```
*Note: ADC is set to 10-bit mode (`analogReadResolution(10)`) for compatibility.*

## 📝 License
MIT
