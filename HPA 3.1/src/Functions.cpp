#include "Functions.h"

#include "Z_Settings.h"

void writePCF8574(byte address, byte value) {
    byte invertedValue = ~value;
    Wire.beginTransmission(address);
    Wire.write(invertedValue);
    Wire.endTransmission();
}

bool checkDevice(byte address) {
    Wire.beginTransmission(address);
    byte error = Wire.endTransmission();
    return (error == 0);  // Возвращает true, если устройство ответило
}