#include "Z_Settings.h"

// Единственные определения глобальных объектов
GyverPortal ui(&LittleFS);
IPAddress apIP(63, 63, 63, 63);

SettingsStruct Settings;
WRStruct WR;
WFStruct WF;

EEManager mem1(WF);  // передаём нашу переменную (фактически её адрес)
EEManager mem2(WR);
EEManager mem3(Settings);
