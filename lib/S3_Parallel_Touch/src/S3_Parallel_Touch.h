#ifndef S3_PARALLEL_TOUCH_H
#define S3_PARALLEL_TOUCH_H

#include <Arduino.h>
#include <TouchScreen.h>
#include <TFT_eSPI.h>

struct TouchPoint {
    int x;
    int y;
    int p; // Pressure
};

class S3_Parallel_Touch {
public:
    // Constructor dengan mapping pin shared
    S3_Parallel_Touch(uint8_t xp, uint8_t yp, uint8_t xm, uint8_t ym, uint16_t rx = 300);

    // Inisialisasi: Atur resolusi ADC dan mode Pin awal
    void begin(uint16_t screenWidth, uint16_t screenHeight);

    // Setup Kalibrasi (Default menggunakan nilai MasterTouch Anda)
    void setCalibration(int minX, int maxX, int minY, int maxY);

    // Membaca sentuhan secara aman (Otomatis Restore Bus Display)
    bool getXY(int &pixel_x, int &pixel_y);

    // Mendapatkan object TouchPoint lengkap
    TouchPoint getPoint();

private:
    TouchScreen _ts;
    uint8_t _xp, _yp, _xm, _ym;
    uint16_t _width, _height;
    
    int _minX = 120, _maxX = 950;
    int _minY = 140, _maxY = 940;
    
    void restorePins();
};

#endif
