#include <Arduino.h>
#include <TFT_eSPI.h>
#include <S3_Parallel_Touch.h>

// Objek Display
TFT_eSPI tft = TFT_eSPI();

// Objek Touch (Library Baru Anda)
// Mapping Pin Shared: XP=7, YP=15, XM=16, YM=8
S3_Parallel_Touch touch(7, 15, 16, 8);

int pixel_x, pixel_y;

void setup() {
  Serial.begin(115200);
  
  // 1. Init Display
  tft.init();
  tft.setRotation(1); // Landscape
  tft.fillScreen(TFT_BLACK);
  
  // 2. Init Touch (Otomatis urusan ADC & Pin Mode)
  touch.begin(tft.width(), tft.height());
  
  // UI Display
  tft.fillRect(0, 0, tft.width(), 40, TFT_NAVY);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("ESP32-S3 Library Spawn Test");

  tft.drawRect(20, 130, tft.width()-40, 150, TFT_DARKGREY);
  tft.setCursor(40, 160);
  tft.print("Use the new library to touch...");
}

void loop() {
  // Spawn Library Touch! Tinggal panggil, beres.
  if (touch.getXY(pixel_x, pixel_y)) {
      
      // Print Serial
      Serial.printf("Library Touch | X: %03d | Y: %03d\n", pixel_x, pixel_y);

      // Feedback di Layar
      tft.fillRect(100, 200, 200, 40, TFT_BLACK);
      tft.setTextColor(TFT_YELLOW);
      tft.setTextSize(3);
      tft.setCursor(40, 210);
      tft.printf("X: %03d  Y: %03d", pixel_x, pixel_y);

      // Visual Dot
      tft.fillCircle(pixel_x, pixel_y, 3, TFT_YELLOW);

      delay(30);
  }
}