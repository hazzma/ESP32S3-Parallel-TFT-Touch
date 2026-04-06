#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <S3_Parallel_Touch.h>

// Definisi Pin (XP=D6, YP=WR, XM=RS, YM=D7)
const int XP = 7, YP = 15, XM = 16, YM = 8; 

TFT_eSPI tft = TFT_eSPI();
S3ParallelTouch touch(XP, YP, XM, YM);

void setup()
{
  Serial.begin(115200);
  
  // Kalibrasi Uno (0-1023)
  analogReadResolution(10); 
  
  // Inisialisasi Touch (minX, maxX, minY, maxY)
  touch.begin(120, 950, 140, 940);
  
  tft.init();
  tft.setRotation(1); // Landscape
  tft.fillScreen(TFT_BLACK);
  
  // UI Display
  tft.fillRect(0, 0, tft.width(), 40, TFT_NAVY);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("ESP32-S3 Library Test");
  
  tft.drawRect(20, 130, tft.width()-40, 150, TFT_DARKGREY);
  tft.setCursor(40, 160);
  tft.print("Touch to draw...");
}

void loop()
{
    // Supaya display bus tidak terganggu terus menerus, 
    // Kita baca touch hanya setiap 20ms sekali (50 FPS).
    static uint32_t lastTouch = 0;
    if (millis() - lastTouch > 20) 
    {
        lastTouch = millis();
        TouchPoint p = touch.getPoint(tft.width(), tft.height(), 1);
        
        if (p.pressed) 
        {
            // Update lari ke Serial Monitor secara terus menerus
            Serial.printf("LOG: X=%d Y=%d P=%d\n", p.x, p.y, p.pressure);
            
            // Visual feedback
            tft.fillCircle(p.x, p.y, 3, TFT_YELLOW);
            
            // Tampilkan angka koordinat di pojok
            tft.fillRect(100, 210, 200, 40, TFT_BLACK);
            tft.setTextColor(TFT_CYAN);
            tft.setCursor(40, 210);
            tft.printf("X:%03d Y:%03d", p.x, p.y);
        }
    }
}