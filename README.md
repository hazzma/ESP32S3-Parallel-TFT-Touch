# TFT_eSPI 3.5" (ILI9488) Parallel 8-bit Touchscreen for ESP32-S3
> **Library Version** - Clean, Module-based implementation.

This project provides a specialized library **`S3_Parallel_Touch`** to handle resistive touchscreens on ESP32-S3 that share pins with the parallel 8-bit display bus.

## 🚀 Key Innovation: Pin Restoration
On the ESP32-S3, high-speed parallel displays (like ILI9488) use the LCD peripheral which takes control of the pins. Reading resistive touch requires `analogRead`, which usually crashes the display bus. 

This library solves this by:
1. Temporarily halting the display bus activity.
2. Reading touch coordinates using 10-bit ADC scaling.
3. **Restoring** pin modes (Digital Output) high before returning, ensuring the display continues to function without artifacts or crashes.

## 🛠 Hardware Mapping (Shared Pins)

| Function | ESP32-S3 GPIO | Note |
| :--- | :--- | :--- |
| **XP** | 7 | Shared with **D6** |
| **XM** | 16 | Shared with **RS/DC** |
| **YP** | 15 | Shared with **WR** |
| **YM** | 8 | Shared with **D7** |

## 📦 How to Install
Simply copy the folder `lib/S3_Parallel_Touch` into your project's `lib` directory.

## 💻 Usage Example

```cpp
#include <S3_Parallel_Touch.h>

// Initialize Touch on Pins: XP, YP, XM, YM
S3_Parallel_Touch touch(7, 15, 16, 8);

void setup() {
  tft.init();
  tft.setRotation(1); // Landscape
  
  // Begin touch with screen dimensions
  touch.begin(tft.width(), tft.height());
}

void loop() {
  int x, y;
  // Use getXY(x,y) to get mapped coordinates automatically
  if (touch.getXY(x, y)) {
    Serial.printf("Touch at X: %d, Y: %d\n", x, y);
    tft.fillCircle(x, y, 2, TFT_YELLOW);
  }
}
```

## ⚙️ Dependencies
- `bodmer/TFT_eSPI`
- `adafruit/Adafruit TouchScreen` (Used as low-level ADC driver)

## 🎯 Calibration
Current calibration set for 3.5" ILI9488 Landscape:
- `TS_MINX = 120, TS_MAXX = 950`
- `TS_MINY = 140, TS_MAXY = 940`
ADC is locked to **10-bit** for compatibility with Arduino Uno reference values.

---
*Created by Antigravity System (2026)*
