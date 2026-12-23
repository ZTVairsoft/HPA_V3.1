#include "Types.h"

int autoMode = 0;            // режим стрельбы 1-одиночка, 2-очередь
int voltValue = 0;           // Значение с аналогового пина
unsigned long voltTime = 0;  // Время с последней проверки напряжения
bool isResFl;                //
float resVoltValue = 0.0;
float procVol = 0.0;
unsigned long lastShot = 0;       // время последнего выстрела
bool isLS;                        // флаг для отсчета времени до сохранения настрела
bool isLSTr = false;              // флаг для трассерки
bool isLD2 = false;               // флаг для второй нагрузки типа бубен
unsigned long tracLastShot = 0;   // время последнего выстрела для трассерки
unsigned long load2Lastshot = 0;  // время последнего выстрела для 2 нагрузки
bool isFlagSafe;                  // флаг предохранителя
bool isFireMode;                  // флаг переключателя режимов огна
bool isTrig;                      // флаг спускового крючка
unsigned long deepSleepTime = 0;  // миллисекунд до ухода в сон
bool isBatSafeFlag = false;       // флаг для отключения в случае разряда аккумулятора
bool isWiFiFlag = true;
unsigned long cycleStartTime = 0;  // начало цикла для многоствольного пулемета
unsigned int cycleTime = 0;        //
int phaseShift = 0;                // фазный сдвиг для многоствольного пулемета
int solenoidCount = 3;
float factVoltage = 0.00;
bool isSetupMode = false;
bool isLastPosPred;
bool isSoundModule = false;  // переменная хранения состояния звукового модуля
unsigned long LSWait = 0;

// состояние переключателей
bool triggerState;
bool safetyState;
bool autoModeState;

// Состояния управления
bool solenoid1Active = false;
bool solenoid2Active = false;

int spupd = 1000;
unsigned long lastspupd;

bool isNewSession = true;

int bulletsRemaining = 0;       // Остаток шаров в магазине
bool magazinePresent = false;   // Магазин установлен
bool chamberedRound = false;    // Один шар уже дослан в камеру

bool wifiOffRequested = false;