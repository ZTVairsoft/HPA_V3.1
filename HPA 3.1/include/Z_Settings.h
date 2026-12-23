#pragma once

#include <ESP8266WiFi.h>
#include <LittleFS.h>
#include <WiFiClient.h>
#define AP_SSID "ZTV"       // логин
#define AP_PASS "12345678"  // пароль от wifi готовой точки доступа

#include <GyverPortal.h>
extern GyverPortal ui;
extern IPAddress apIP;

#include <EEManager.h>  // подключаем либу
extern EEManager mem1;  // передаём нашу переменную (фактически её адрес)
extern EEManager mem2;
extern EEManager mem3;


#include <Wire.h>

#include "gpio.h"
#include "user_interface.h"

#include "Config.h"

struct SettingsStruct {               // структура в которой хранятся настройки
    unsigned int shotTime = 25;       // 1. время в милисекундах открытия клапана
    int shotWait = 25;                // 2. время в милисекундах закрытия клапана
    int convSel = false;              // 3. настройка конвертации для нормально замкнутых (1) и нормально открытых контактов (0) для переключателя режимов огня
    int numOfShotsSemi = 5;           // 4. Количество выстрелов при одиночном режиме
    int numOfShotsAuto = 55;          // 5. Количество выстрелов при автоматическом режиме стрельбы
    int weightBall = 0.28;            // 6. Вес шара
    int Mode = 0;                     // 7. Тип стрельбы //подрежим стрельбы //0-автомат //1-снайпер //2-CQB //3-пулемет
    int delForErr = 1;                // 8. Задержка от дребезга
    int timeLastShot = 1;             // 9. время после последнего выстрела для сохранения количества совершенных выстрелов в eeprom
    int writeCount = 0;               // 15. Кол-во записей в eeprom. Заявлено что eeprom esp поддерживает около 10.000 перезаписей после чего сделать переход к следующей ячейке.
    int shotDelay = 0;                // задержка между выстрелами
    int convTrig = false;             // конвертация спускового крючка, 0 - нормально замкнутый, 1 - нормально разомкнутый
    bool isDoubleShot = false;        // включение двойного выстрела
    bool isConvSafe = false;          // конвертация предохранителя
    bool isTracer = 0;                // включение трассерки
    int tracTime = 1;                 // секунд до отключения трассерной подсветки
    float voltCorr = 1.0;             // напряжение для рассчета напряжения на аккумуляторе
    float divR1 = 120.0;              // сопротивление R1 на делителе
    float divR2 = 10.0;               // сопротивление R2 на делителе
    int batType = 0;                  // тип литиевого аккумулятора, 0-2s, 1-3s
    bool isDeepSleep = false;         // переключатель глубокого сна
    unsigned int deepSleepMin = 120;  // минут до ухода в глубокий сон
    bool isBatSafe = 0;               // отключение в случае разряда аккумулятора
    bool isSWProgSafe = false;        // отключение програмного предохранителя (если включен то нельзя воспользоваться I2C)
    int del2SolBegin = 2;             // задержка на выдвижение нозла перед выстрелом
    int del2SolEnd = 2;               // Задержка на задвигание после выстрела
    int PCB = 2;                      // Платапо умолчанию АК
    int HPAsystemType = 0;            // Тип ВВД системы по умолчанию
    int Load2Select = 0;              // Тип работы нагрузки
    int Load3Select = 0;              // Тип работы нагрузки
    bool reverseSolenoid2 = false;
    bool openBolt = true;
    int TwoThreeBurrelMG = 1;  // Количество стволов в пулемете 0 - 2 ствола, 1 - 3 ствола
    bool isLoad2 = 0;          // Включение 2 нагрузки
    int Load2Time = 1;         // время включения нагрузки
    int FireType = 0;          // режим стрельбы 0 - синус, 1 - одновременная
    bool otkat = 0;
    int load2PWMDej = 0;
    int load2PWMRab = 0;
    int load3PWMDej = 0;
    int load3PWMRab = 0;
    bool isLightSleep = true;
    bool isNightMode = true;
    bool isSoundModule = false;
    int SMVolume = 20;
    int SMReleaseMagSound = 0;
    int SMConnectMagSound = 0;
    int SMSingleShotSound = 0;
    int SMMachineGunSound = 0;
    bool isMagSensor = false;   // Считывание наличия примкнутого магазина false - не использовать, true - использовать
    bool isMagSensorInvert = false; // Инверсия датчика
    int bulletsInMag = 30;   // кол-во шаров в магазине
    uint8_t screenMode = 0;  // Режим экрана (0-3)

};
extern SettingsStruct Settings;  // Название структуры к которой обращаемся

struct WRStruct {                           // структура в которой храним настрел
    unsigned long shotCount = 0;            // 1. общий счетчик за всё время
    unsigned long sessionHistory[HISTORY_SIZE];       // 2. Круговой массив на 10 включений
    uint8_t historyHead = 0;                // Индекс текущей (последней) ячейки
    unsigned long shotCountResettable = 0;  // 3. Сбрасываемый счетчик по кнопке
    int writeCount = 0;                     // кол-во записей в eeprom
};
extern WRStruct WR;

struct WFStruct {
    String WF_SSID = "ZTV_HPA";
    String WF_PASS = "12345678";
    bool apply = 1;
};
extern WFStruct WF;