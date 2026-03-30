#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <TouchScreen.h>

#define MINPRESSURE 10
#define MAXPRESSURE 1000

TFT_eSPI tft = TFT_eSPI();       // Invoke custom library

// Konfigurasi Pin TouchScreen (Shared dengan Display Data/Control)
// Mapping berdasarkan referensi: XP=D6, XM=RS, YP=WR, YM=D7
const int XP = 7, XM = 16, YP = 15, YM = 8; 

// Kalibrasi dari MasterTouch (Uno Reference)
// Kita gunakan analogReadResolution(10) agar skala 0-1023 sama dengan Uno
const int TS_MINX = 120, TS_MAXX = 950;
const int TS_MINY = 140, TS_MAXY = 940;

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);
int pixel_x, pixel_y;

bool Touch_getXY(void)
{
    TSPoint p = ts.getPoint();
    
    // Sangat Penting: Kembalikan mode pin setelah dibaca oleh TouchScreen library
    pinMode(XM, OUTPUT);
    digitalWrite(XM, HIGH);
    pinMode(YP, OUTPUT);
    digitalWrite(YP, HIGH);
    pinMode(XP, OUTPUT);
    pinMode(YM, OUTPUT);

    bool pressed = (p.z > MINPRESSURE && p.z < MAXPRESSURE);
   
    if (pressed) 
    {
        // LOGIKA MAPPING BERDASARKAN MASTERTOUCH (LANDSCAPE)
        // Swap XY: X pakai p.y, Y pakai p.x
        // Invert X: true (tft.width() sampai 0)
        // Invert Y: false (0 sampai tft.height())
        pixel_x = map(p.y, TS_MINY, TS_MAXY, tft.width(), 0); 
        pixel_y = map(p.x, TS_MINX, TS_MAXX, 0, tft.height());
       
        // Cetak ke Serial untuk verifikasi
        Serial.printf("TOUCH | Raw X:%d, Y:%d | Pixel X:%3d, Y:%3d | Pres:%d\n", 
                      p.x, p.y, pixel_x, pixel_y, p.z);
    }
    return pressed;
}

void setup()
{
  Serial.begin(115200);
  
  // PAKSA ADC KE 10-BIT agar mapping Uno (0-1023) kompatibel
  analogReadResolution(10);
  
  delay(1000);
  Serial.println("\n--- CALIBRATED TOUCH TEST (Referencing MasterTouch) ---");
  
  tft.init();
  tft.setRotation(1); // Landscape
  tft.fillScreen(TFT_BLACK);
  
  // UI header
  tft.fillRect(0, 0, tft.width(), 40, TFT_NAVY);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("ESP32-S3 TFT Parallel Test");

  tft.drawRect(20, 130, tft.width()-40, 150, TFT_DARKGREY);
  tft.setCursor(40, 160);
  tft.print("Touch the screen area...");
}

void loop()
{
    if (Touch_getXY()) 
    {
        // Update Koordinat di layar
        tft.fillRect(100, 200, 200, 60, TFT_BLACK);
        tft.setTextColor(TFT_CYAN);
        tft.setTextSize(3);
        
        tft.setCursor(40, 210);
        tft.printf("X: %03d", pixel_x);
        tft.setCursor(180, 210);
        tft.printf("Y: %03d", pixel_y);

        // Visual feedback (titik kuning)
        tft.fillCircle(pixel_x, pixel_y, 3, TFT_YELLOW);
        
        // Sedikit delay agar serial tidak terlalu cepat/spam
        delay(30); 
    }
}