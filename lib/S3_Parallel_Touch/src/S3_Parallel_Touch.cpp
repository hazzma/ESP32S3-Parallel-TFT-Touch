#include "S3_Parallel_Touch.h"

S3_Parallel_Touch::S3_Parallel_Touch(uint8_t xp, uint8_t yp, uint8_t xm, uint8_t ym, uint16_t rx)
    : _ts(xp, yp, xm, ym, rx), _xp(xp), _yp(yp), _xm(xm), _ym(ym) {
}

void S3_Parallel_Touch::begin(uint16_t screenWidth, uint16_t screenHeight) {
    _width = screenWidth;
    _height = screenHeight;

    // Paksa mode ADC 10-bit agar akurasi sama dengan Arduino Uno
    analogReadResolution(10);
    
    // Inisialisasi awal Pin mode display agar bus siap
    restorePins();
}

void S3_Parallel_Touch::setCalibration(int minX, int maxX, int minY, int maxY) {
    _minX = minX;
    _maxX = maxX;
    _minY = minY;
    _maxY = maxY;
}

bool S3_Parallel_Touch::getXY(int &pixel_x, int &pixel_y) {
    TSPoint p = _ts.getPoint();
    
    // KRUSIAL: Restore pin agar layar tidak "Hancur" (Shared data pins)
    restorePins();

    // Pressure threshold
    if (p.z > 10 && p.z < 1000) {
        
        // Logika Landscape (Swap XY + Invert X)
        pixel_x = map(p.y, _minY, _maxY, _width, 0); 
        pixel_y = map(p.x, _minX, _maxX, 0, _height);
        
        return true;
    }
    
    pixel_x = -1;
    pixel_y = -1;
    return false;
}

TouchPoint S3_Parallel_Touch::getPoint() {
    TSPoint p = _ts.getPoint();
    restorePins();
    
    int tx, ty;
    if (p.z > 10 && p.z < 1000) {
        tx = map(p.y, _minY, _maxY, _width, 0); 
        ty = map(p.x, _minX, _maxX, 0, _height);
    } else {
        tx = -1; ty = -1;
    }
    
    return {tx, ty, (int)p.z};
}

void S3_Parallel_Touch::restorePins() {
    // Mode Pin Display (Menjamin pin kembali ke mode digital output tinggi)
    pinMode(_xm, OUTPUT);
    digitalWrite(_xm, HIGH);
    pinMode(_yp, OUTPUT);
    digitalWrite(_yp, HIGH);
    pinMode(_xp, OUTPUT);
    pinMode(_ym, OUTPUT);
}
