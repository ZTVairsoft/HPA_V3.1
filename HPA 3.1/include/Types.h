#pragma once

extern int autoMode;            // режим стрельбы 1-одиночка, 2-очередь
extern int voltValue;           // Значение с аналогового пина
extern unsigned long voltTime;  // Время с последней проверки напряжения
extern bool isResFl;                //
extern float resVoltValue;
extern float procVol;
extern unsigned long lastShot;       // время последнего выстрела
extern bool isLS;                        // флаг для отсчета времени до сохранения настрела
extern bool isLSTr;              // флаг для трассерки
extern bool isLD2;               // флаг для второй нагрузки типа бубен
extern unsigned long tracLastShot;   // время последнего выстрела для трассерки
extern unsigned long load2Lastshot;  // время последнего выстрела для 2 нагрузки
extern bool isFlagSafe;                  // флаг предохранителя
extern bool isFireMode;                  // флаг переключателя режимов огна
extern bool isTrig;                      // флаг спускового крючка
extern unsigned long deepSleepTime;  // миллисекунд до ухода в сон
extern bool isBatSafeFlag;       // флаг для отключения в случае разряда аккумулятора
extern bool isWiFiFlag;
extern unsigned long cycleStartTime;  // начало цикла для многоствольного пулемета
extern unsigned int cycleTime;        //
extern int phaseShift;                // фазный сдвиг для многоствольного пулемета
extern int solenoidCount;
extern float factVoltage;
extern bool isSetupMode;
extern bool isLastPosPred;
extern bool isSoundModule;  // переменная хранения состояния звукового модуля
extern unsigned long LSWait;

// состояние переключателей
extern bool triggerState;
extern bool safetyState;
extern bool autoModeState;

// Состояния управления
extern bool solenoid1Active;
extern bool solenoid2Active;

extern int spupd;
extern unsigned long lastspupd;

extern bool isNewSession; // Флаг в оперативной памяти (сбрасывается при каждом перезапуске ESP)

extern int bulletsRemaining;       // Остаток шаров в магазине
extern bool magazinePresent;   // Магазин установлен
extern bool chamberedRound;    // Один шар уже дослан в камеру

extern bool wifiOffRequested;   // флаг отключения wifi