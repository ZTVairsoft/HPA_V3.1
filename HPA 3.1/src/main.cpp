#include "Battery.h"
#include "Config.h"
#include "Functions.h"
#include "Shots.h"
#include "Sleep.h"
#include "Types.h"
#include "Web.h"
#include "Z_Settings.h"
#include "Magazine.h"
#include "Display.h"

//void printSystemInfo() {
//    Serial.printf(
//        "Heap: %u | Max block: %u | Fragmentation: %u%%\n",
//        ESP.getFreeHeap(),
//        ESP.getMaxFreeBlockSize(),
//        ESP.getHeapFragmentation());
//}

void setup() {
    Serial.begin(115200);
    gpio_init();
    EEPROM.begin(2000);

    DisplayInit();
    DisplayUpdate();

    if (MODEL == 1) {
        pinMode(PEREFER, OUTPUT);
        digitalWrite(PEREFER, LOW);
    }

    mem1.begin(0, 'd');
    mem2.begin(mem1.nextAddr(), 'd');
    mem3.begin(mem2.nextAddr(), 'd');

    Wire.begin();

    if (digitalRead(TRIGPIN) == Settings.convTrig && WF.apply == 0) {  // если переключатель режимов нажат то запускается wifi
        WiFi.mode(WIFI_STA);
        WiFi.begin(AP_SSID, AP_PASS);
        while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            Serial.print(".");
        }
        Serial.println(WiFi.localIP());
        Serial.println(WF.WF_SSID);
        Serial.println(WF.WF_PASS);
        Serial.println(WF.apply);
    } else if (digitalRead(TRIGPIN) == Settings.convTrig) {
        isWiFiFlag = false;
        isSetupMode = true;
        WiFi.mode(WIFI_AP);
        bool configResult = WiFi.softAPConfig(
            apIP,
            apIP,
            IPAddress(255, 255, 255, 0));

        Serial.printf("AP config: %s\n", configResult ? "OK" : "FAIL");

        bool apResult = WiFi.softAP(WF.WF_SSID, WF.WF_PASS);

        Serial.printf("AP start: %s\n", apResult ? "OK" : "FAIL");
        Serial.print("AP IP: ");
        Serial.println(WiFi.softAPIP());
    } else {
        WiFi.mode(WIFI_OFF);
        WiFi.forceSleepBegin();
        isWiFiFlag = true;
        isSetupMode = false;
        delay(10);
    }

    // Инициализация файловой системы
    if (!LittleFS.begin()) {
        Serial.println("LittleFS ERROR");
    } else {
        Serial.println("LittleFS OK");
    }

    //ui.setBufferSize(3000);

    // Настройка веб-интерфейса
    ui.attachBuild(build);
    ui.attach(action);

    // Настройка OTA
    ui.enableOTA();
    ui.downloadAuto(true);

    // Ответы на служебные запросы проверки интернета
    //ui.server.on("/generate_204", []() {
    //    ui.server.send(204, "text/plain", "");
    //});

    //ui.server.on("/gen_204", []() {
    //    ui.server.send(204, "text/plain", "");
    //});

    // Запуск веб-сервера
    ui.start();

    Serial.println("GyverPortal started");

    pinMode(SOLPIN, OUTPUT);
    pinMode(SOLPIN2, OUTPUT);
    pinMode(TRIGPIN, INPUT);
    pinMode(FIREMODESW, INPUT);
    pinMode(TRACER, OUTPUT);

    digitalWrite(SOLPIN, LOW);
    digitalWrite(SOLPIN2, LOW);
    digitalWrite(TRACER, LOW);

    if (Settings.reverseSolenoid2 == true && Settings.HPAsystemType == DSOL) {
        digitalWrite(SOLPIN2, HIGH);  // Нормально выдвинут - подаем HIGH для задвижения
        solenoid2Active = false;
    } else {
        digitalWrite(SOLPIN2, LOW);  // Нормально задвинут
        solenoid2Active = false;
    }

    if (Settings.HPAsystemType == NONSINGLESYSTEM) {
        cycleTime = Settings.shotTime + Settings.shotWait;
    }

    if (Settings.isSWProgSafe || Settings.isMagSensor) {
        pinMode(PROGSAFE, INPUT);
    }
    MagazineInit();

    if (WR.writeCount == 0) {
        digitalWrite(SOLPIN, HIGH);
        digitalWrite(SOLPIN2, HIGH);
        digitalWrite(TRACER, HIGH);
        delay(100);
        digitalWrite(SOLPIN, LOW);
        digitalWrite(SOLPIN2, LOW);
        digitalWrite(TRACER, LOW);
    }

    if (checkDevice(ADDR_SOUND_MODULE)) {
        Serial.println("Звуковой модуль найден!");
        writePCF8574(ADDR_SOUND_MODULE, 0);
        if (Settings.isSoundModule) isSoundModule = true;
        else isSoundModule = false;
    } else {
        Serial.println("Звуковой модуль не подключен!");
        isSoundModule = false;
    }

    if (isWiFiFlag == true && Settings.isSoundModule == true) {
    }
}

void loop() {
    MagazineUpdate();
    ui.tick();
    DisplayTick();

    // Запрос приходит из обработчика GyverPortal. Выключаем Wi-Fi уже после
    // ui.tick(), чтобы не оборвать HTTP-ответ на нажатие кнопки.
    if (wifiOffRequested) {
        wifiOffRequested = false;
        isWiFiFlag = true;   // Снимаем программную блокировку стрельбы для режима игры.
        isSetupMode = false; // Возвращаем обычный режим работы.

        Serial.println("Wi-Fi disabled from web interface");
        WiFi.mode(WIFI_OFF);
        WiFi.forceSleepBegin();
    }

    mem1.tick();
    mem2.tick();
    mem3.tick();

    //static unsigned long heapTimer = 0;
    //if (millis() - heapTimer >= 3000) {
    //    heapTimer = millis();
    //    printSystemInfo();
    //}

    if (isSetupMode == false && millis() - lastShot >= 10000 && isLS == 1) {  // сохранение настрела если не включен WiFi
        WR.writeCount++;
        mem2.update();
        isLS = 0;
    }

    if (Settings.isLoad2 == 1 && isLD2 == 1) {
        switch (Settings.Load2Select) {
            case DELAFTERSHOTSEC:
                if (load2Lastshot + (Settings.Load2Time * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    digitalWrite(SOLPIN2, LOW);
                    isLD2 = 0;
                }
                break;
            case DELAFTERSHOTMIN:
                if (load2Lastshot + (Settings.Load2Time * 1000 * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    digitalWrite(SOLPIN2, LOW);
                    isLD2 = 0;
                }
                break;
            case TRASHOP:
                if (load2Lastshot + (Settings.Load2Time * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    analogWrite(SOLPIN2, map(Settings.load2PWMDej, 0, 100, 0, 255));
                    isLD2 = 0;
                }
                break;
            case BUBEN:
                if (load2Lastshot + (Settings.Load2Time * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    digitalWrite(SOLPIN2, LOW);
                    isLD2 = 0;
                }
                break;
        }
    }

    if (Settings.isTracer == 1 && isLSTr == 1) {
        switch (Settings.Load3Select) {
            case DELAFTERSHOTSEC:
                if (tracLastShot + (Settings.tracTime * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    digitalWrite(TRACER, LOW);
                    isLSTr = 0;
                }
                break;
            case DELAFTERSHOTMIN:
                if (tracLastShot + (Settings.tracTime * 1000 * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    digitalWrite(TRACER, LOW);
                    isLSTr = 0;
                }
                break;
            case TRASHOP:
                if (tracLastShot + (Settings.tracTime * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    analogWrite(TRACER, map(Settings.load3PWMDej, 0, 100, 0, 255));
                    isLSTr = 0;
                }
                break;
            case BUBEN:
                if (tracLastShot + (Settings.tracTime * 1000) <= millis()) {  // ВЫключение трассерки после заданного времени после выстрела
                    digitalWrite(TRACER, LOW);
                    isLSTr = 0;
                }
                break;
        }
    }

    if (millis() - voltTime > 2000) {  // проверка напряжения
        Volt();
    }

    if (millis() - lastShot >= Settings.deepSleepMin * 60000 && Settings.isDeepSleep && isSetupMode == false) {
        // Переход в глубокий сон
        Serial.println("сон");  // засыпает и не просыпается зараза
        enterDeepSleep();
    }

    if (isBatSafeFlag == true) {
        // Переход в глубокий сон
        Serial.println("низкий заряд");  // засыпает и не просыпается зараза
        enterDeepSleep();
    }

    if (millis() - lastShot >= LIGHTSLEEPTIME && isSetupMode == false && Settings.isLightSleep == true) {
        lastShot = millis();
        light_sleep();
        delay(1);
        WiFi.mode(WIFI_OFF);
        WiFi.forceSleepBegin();
    }

    CheckButtons();

    autoMode = autoModeState ? 2 : 1;

    if (safetyState == true || isWiFiFlag == false) {
        // Если предохранитель нажат, соленоид отключен
        digitalWrite(SOLPIN, LOW);
        return;
    }

    if (triggerState == true) {  // проверка нажатия на спуск

        switch (Settings.PCB) {
            //
            case CUSTOMGUN:
                switch (Settings.HPAsystemType) {
                    case SSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DOUBLEBURREL:
                        break;
                    case NONSINGLESYSTEM:
                        runSolenoidSinus();
                        break;
                }
                break;
            case M4:
                switch (Settings.HPAsystemType) {
                    case SSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DOUBLEBURREL:
                        break;
                    case NONSINGLESYSTEM:
                        runSolenoidSinus();
                        break;
                }
                break;
            case AK:
                switch (Settings.HPAsystemType) {
                    case SSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DOUBLEBURREL:
                        break;
                    case NONSINGLESYSTEM:
                        runSolenoidSinus();
                        break;
                }
                break;
            case M4A:
                switch (Settings.HPAsystemType) {
                    case SSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DSOL:
                        SwModeSingleDoubleSolenoid();
                        break;
                    case DOUBLEBURREL:
                        break;
                    case NONSINGLESYSTEM:
                        runSolenoidSinus();
                        break;
                }
                break;
            case KAC:
                switch (Settings.HPAsystemType) {
                    case SSOL:
                        AutoShot();
                        break;
                    case DSOL:
                        AutoShot();
                        break;
                    case DOUBLEBURREL:
                        break;
                    case NONSINGLESYSTEM:
                        runSolenoidSinus();
                        break;
                }
                break;
            default:
                Serial.println("SELECT HPA");
                break;
        }
    }
    if (Serial.available()) {
        char c = Serial.read();

        // Команда 'r' - ручной сброс системы
        if (c == 'r' || c == 'R') {
            mem1.reset();  // Сброс настроек
            mem3.reset();
            Serial.println("Сброс");
            ESP.restart();
        }
    }
}