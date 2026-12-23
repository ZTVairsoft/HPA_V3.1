#pragma once

#include <Arduino.h>

void writePCF8574(byte address, byte value);

bool checkDevice(byte address);