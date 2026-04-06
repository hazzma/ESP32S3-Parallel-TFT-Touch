# ESP32-S3 8-bit Parallel TFT Touch

A robust implementation for driving 8-bit parallel TFT displays with integrated resistive touch on the **ESP32-S3**. This project features a custom library designed specifically to handle panels where the touch pins (**XP, YP, XM, YM**) are shared with the high-speed 8-bit parallel data bus.

## The Problem
Standard libraries like `TFT_eSPI` (on S3 Parallel mode) take full control of the binary bus pins. Reading a resistive touch panel requires switching these pins to Analog/Digital Input mode. If done incorrectly, the high-speed LCD controller on the S3 can desync, resulting in a blank white screen.

## The Solution
This project includes a dedicated `S3_Parallel_Touch` library that:
1.  Pauses/Interacts with the bus safely.
2.  Performs touch coordinate mapping.
3.  **Restores the bus pin modes** immediately after reading so the display continues to function smoothly.
4.  Implement **rate-limiting** to prevent display flicker and hardware hang-ups.

---

## Hardware Pin Mapping
Default configuration used in this project:

| Screen Pin | ESP32-S3 Pin | Touch Designation | Bus Shared With |
| :--- | :--- | :--- | :--- |
| D6 | **GPIO 7** | **XP** | Data Bit 6 |
| RS / DC | **GPIO 16** | **XM** | Register Select |
| WR | **GPIO 15** | **YP** | Write Strobe |
| D7 | **GPIO 8** | **YM** | Data Bit 7 |

*Note: Data D0-D5 use GPIO 1-6. CS=17, RST=48, RD=14.*

---

## How to Use the Library

### 1. Installation
Copy the `lib/S3_Parallel_Touch` folder to your project's `lib` directory.

### 2. Initialization
In your `setup()`, it is essential to set the ADC resolution to **10-bit** if your calibration data comes from an Arduino Uno.

```cpp
#include <S3_Parallel_Touch.h>

S3ParallelTouch touch(XP, YP, XM, YM);

void setup() {
    analogReadResolution(10); // Match 10-bit calibration scale
    touch.begin(120, 950, 140, 940); // (minX, maxX, minY, maxY)
}
```

### 3. Reading Touch
To avoid overwhelming the LCD bus, poll the touch at a controlled interval (e.g., 20ms or 50Hz).

```cpp
void loop() {
    static uint32_t lastTouch = 0;
    if (millis() - lastTouch > 20) {
        lastTouch = millis();
        
        // screenWidth, screenHeight, rotation
        TouchPoint p = touch.getPoint(320, 480, 1); 
        
        if (p.pressed) {
            Serial.printf("X: %d, Y: %d\n", p.x, p.y);
        }
    }
}
```

## Dependencies
- [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)
- [Adafruit TouchScreen](https://github.com/adafruit/Adafruit_TouchScreen)
