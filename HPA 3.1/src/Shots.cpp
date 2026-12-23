#include "Shots.h"

#include "Config.h"
#include "Display.h"
#include "Functions.h"
#include "Magazine.h"
#include "Types.h"
#include "Z_Settings.h"

void registerShot() {
    // 1. Общий счетчик
    WR.shotCount++;

    // 3. Сбрасываемый счетчик
    WR.shotCountResettable++;

    // 2. Логика кругового массива для текущей сессии
    if (isNewSession) {
        // Переходим к следующей ячейке по кругу (0 -> 1 -> ... -> 9 -> 0)
        WR.historyHead = (WR.historyHead + 1) % 10;
        // Начинаем отсчет новой сессии с 1
        WR.sessionHistory[WR.historyHead] = 1;
        // Отмечаем, что сдвиг в этом включении уже выполнен
        isNewSession = false;
    } else {
        // Просто увеличиваем значение в текущей ячейке
        WR.sessionHistory[WR.historyHead]++;
    }

    // DisplayUpdate();
}

// Функция для кнопки сброса из GyverPortal
void resetThirdCounter() {
    WR.shotCountResettable = 0;
    mem2.update();
}

void FireSolenoid() {
    digitalWrite(SOLPIN, HIGH);  // Открываем соленоид
    delay(Settings.shotTime);    // Задержка в открытом состоянии
    lastShot = millis();
    isLS = 1;
    if (Settings.isLoad2 == 1) {
        switch (Settings.Load2Select) {
            case DELAFTERSHOTSEC:
                isLD2 = 1;
                load2Lastshot = millis();
                digitalWrite(SOLPIN2, HIGH);
                break;
            case DELAFTERSHOTMIN:
                isLD2 = 1;
                load2Lastshot = millis();
                digitalWrite(SOLPIN2, HIGH);
                break;
            case TRASHOP:
                isLD2 = 1;
                load2Lastshot = millis();
                analogWrite(SOLPIN2, map(Settings.load2PWMRab, 0, 100, 0, 255));
                break;
            case BUBEN:
                isLD2 = 1;
                load2Lastshot = millis();
                analogWrite(SOLPIN2, map(Settings.load2PWMRab, 0, 100, 0, 255));
                break;
            default:
                break;
                //
        }
    }

    if (Settings.isTracer == 1) {
        switch (Settings.Load3Select) {
            case DELAFTERSHOTSEC:
                isLSTr = 1;
                tracLastShot = millis();
                digitalWrite(TRACER, HIGH);
                break;
            case DELAFTERSHOTMIN:
                isLSTr = 1;
                tracLastShot = millis();
                digitalWrite(TRACER, HIGH);
                break;
            case TRASHOP:
                isLSTr = 1;
                tracLastShot = millis();
                analogWrite(TRACER, map(Settings.load3PWMRab, 0, 100, 0, 255));
                break;
            case BUBEN:
                isLSTr = 1;
                tracLastShot = millis();
                analogWrite(TRACER, map(Settings.load3PWMRab, 0, 100, 0, 255));
                break;
            default:
                break;
        }
    }

    digitalWrite(SOLPIN, LOW);  // Отключаем соленоид
    LSWait = millis();
    registerShot();  // +1 к счетчику выстрелов
}

void WaitForTriggerRelease() {
    while (triggerState == true) {
        triggerState = !digitalRead(TRIGPIN) ^ Settings.convTrig;  // Проверяем состояние спуска
        delay(1);
    }
    // writePCF8574(ADDR_SOUND_MODULE, 0);
}

void PerformShot() {
    FireSolenoid();
    unsigned long waitTime = (unsigned long)Settings.shotWait;
    while (millis() - LSWait <= waitTime) {
        yield();
        ESP.wdtFeed();
    }

    // delay(Settings.shotWait);  // Задержка между выстрелами
}

void setSolenoid1(bool state) {
    digitalWrite(SOLPIN, state ? HIGH : LOW);
}

void setSolenoid2(bool state) {
    digitalWrite(SOLPIN2, state ? LOW : HIGH);
}

void ActionFire() {
    // Действия при выстреле
    lastShot = millis();
    isLS = 1;
    registerShot();  // +1 к счетчику выстрелов
}

void ActionTrac() {
    if (Settings.isTracer == 1) {
        switch (Settings.Load3Select) {
            case DELAFTERSHOTSEC:
                isLSTr = 1;
                tracLastShot = millis();
                digitalWrite(TRACER, HIGH);
                break;
            case DELAFTERSHOTMIN:
                isLSTr = 1;
                tracLastShot = millis();
                digitalWrite(TRACER, HIGH);
                break;
            case TRASHOP:
                isLSTr = 1;
                tracLastShot = millis();
                analogWrite(TRACER, map(Settings.load3PWMRab, 0, 100, 0, 255));
                break;
            case BUBEN:
                isLSTr = 1;
                tracLastShot = millis();
                analogWrite(TRACER, map(Settings.load3PWMRab, 0, 100, 0, 255));
                break;
            default:
                break;
        }
    }
}

void NO_NIN_0() {  // для конфигурации 1-0-НУ или 0-1-НУ
    ActionTrac();
    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(false);
            break;
        case true:
            setSolenoid2(true);
            break;
    }
    delay(Settings.del2SolBegin);

    setSolenoid1(true);
    delay(Settings.shotTime);

    setSolenoid1(false);
    delay(Settings.del2SolEnd);

    ActionFire();

    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(true);
            break;
        case true:
            setSolenoid2(false);
            break;
    }
    delay(Settings.shotWait);
}

void NO_IN_OK() {  // для конфигурации 1-1-0 или 0-0-0
    ActionTrac();
    setSolenoid1(true);
    delay(Settings.shotTime);

    setSolenoid1(false);
    delay(Settings.del2SolEnd);

    ActionFire();

    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(false);
            break;
        case true:
            setSolenoid2(true);
            break;
    }
    delay(Settings.shotWait);

    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(true);
            break;
        case true:
            setSolenoid2(false);
            break;
    }
    delay(Settings.del2SolBegin);
}

void NO_IN_ON() {  // для конфигурации 1-1-1 или 0-0-1
    ActionTrac();
    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(false);
            break;
        case true:
            setSolenoid2(true);
            break;
    }
    delay(Settings.shotWait);

    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(true);
            break;
        case true:
            setSolenoid2(false);
            break;
    }
    delay(Settings.del2SolBegin);

    setSolenoid1(true);
    delay(Settings.shotTime);

    setSolenoid1(false);
    delay(Settings.del2SolEnd);

    ActionFire();

    switch (Settings.reverseSolenoid2) {
        case false:
            setSolenoid2(true);
            break;
        case true:
            setSolenoid2(false);
            break;
    }
    // delay(Settings.shotWait);
}

void DoubleSolenoidCycle(uint8_t p1, uint8_t p2, uint8_t p3) {
    uint8_t state = (p1 << 2) | (p2 << 1) | p3;
    switch (state) {
        case 0b010:  // 0-1-0
        case 0b100:  // 1-0-0
            NO_NIN_0();
            // Serial.println("F1");
            break;

        case 0b110:  // 1-1-0
        case 0b000:  // 0-0-0
            NO_IN_OK();
            // Serial.println("F2");
            break;

        case 0b111:  // 1-1-1
        case 0b001:  // 0-0-1
            NO_IN_ON();
            // Serial.println("F3");
            break;
    }
}

void AutoShot() {  // Автоматический огонь
    if (Settings.numOfShotsAuto > 0) {
        int count = 0;
        while (count < Settings.numOfShotsAuto && triggerState == true) {
            // writePCF8574(ADDR_SOUND_MODULE, Settings.SMMachineGunSound);
            if (!MagazineStartShot()) break;
            if (Settings.HPAsystemType == SSOL) {
                PerformShot();
            } else if (Settings.HPAsystemType == DSOL) {
                DoubleSolenoidCycle(Settings.openBolt, Settings.reverseSolenoid2, Settings.otkat);
            }
            count++;
            // writePCF8574(ADDR_SOUND_MODULE, 0);
            triggerState = !digitalRead(TRIGPIN) ^ Settings.convTrig;
            if (triggerState == false) {
                break;
            }
        }
    } else {
        while (triggerState == true) {
            // writePCF8574(ADDR_SOUND_MODULE, Settings.SMMachineGunSound);
            if (!MagazineStartShot()) break;
            if (Settings.HPAsystemType == SSOL) {
                PerformShot();
            } else if (Settings.HPAsystemType == DSOL) {
                DoubleSolenoidCycle(Settings.openBolt, Settings.reverseSolenoid2, Settings.otkat);
            }
            triggerState = !digitalRead(TRIGPIN) ^ Settings.convTrig;
            if (triggerState == false) {
                break;
            }
            // writePCF8574(ADDR_SOUND_MODULE, 0);
        }
    }
    WaitForTriggerRelease();
}

void DoubleShot() {  // двойной выстрел для CQB
    if (MagazineStartShot()) {
        if (Settings.HPAsystemType == SSOL) {
            PerformShot();
        } else if (Settings.HPAsystemType == DSOL) {
            DoubleSolenoidCycle(Settings.openBolt, Settings.reverseSolenoid2, Settings.otkat);
        }
    }

    WaitForTriggerRelease();

    // Второй выстрел проверяется отдельно: магазин мог опустеть после первого.
    if (MagazineStartShot()) {
        if (Settings.HPAsystemType == SSOL) {
            PerformShot();
        } else if (Settings.HPAsystemType == DSOL) {
            DoubleSolenoidCycle(Settings.openBolt, Settings.reverseSolenoid2, Settings.otkat);
        }
    }
}

void SingleShot() {  // одиночка
    if (MagazineStartShot()) {
        if (Settings.HPAsystemType == SSOL) {
            PerformShot();
        } else if (Settings.HPAsystemType == DSOL) {
            DoubleSolenoidCycle(Settings.openBolt, Settings.reverseSolenoid2, Settings.otkat);
        }
    }

    if (Settings.Mode == SNIPERMODE) {
        delay(Settings.shotDelay);
    }
    WaitForTriggerRelease();
    Serial.println("SS");
}

void ShortShot() {  // короткие очереди
    int count = 0;
    while (count < Settings.numOfShotsSemi && triggerState == true) {
        if (!MagazineStartShot()) break;
        // if (isSoundModule) writePCF8574(ADDR_SOUND_MODULE, Settings.SMSingleShotSound);
        if (Settings.HPAsystemType == SSOL) {
            PerformShot();
        } else if (Settings.HPAsystemType == DSOL) {
            DoubleSolenoidCycle(Settings.openBolt, Settings.reverseSolenoid2, Settings.otkat);
        }
        count++;
        // writePCF8574(ADDR_SOUND_MODULE, 0);
        triggerState = !digitalRead(TRIGPIN) ^ Settings.convTrig;
        if (triggerState == false) {
            break;
        }
    }
    WaitForTriggerRelease();
}

void SwModeSingleDoubleSolenoid() {
    switch (Settings.Mode) {
        case AUTOMODE:  // режим автомата
            if (autoMode == SEMI) ShortShot();
            else AutoShot();
            break;
        case SNIPERMODE:  // режим снайпера
            SingleShot();
            break;
        case CQBMODE:  // режим CQB
            if (Settings.isDoubleShot) DoubleShot();
            else SingleShot();
            break;
        case MACHINEGUNMODE:  // режим пулемета
            AutoShot();
            break;
    }
}

void NightModeRelease() {
    if (Settings.isSoundModule && isSoundModule) {
        // writePCF8574(ADDR_SOUND_MODULE, Settings.SMReleaseMagSound);
    }
    if (Settings.Load2Select >= 4) {
        digitalWrite(SOLPIN2, LOW);
        isLD2 = 0;
    }
    if (Settings.Load3Select == 4) {
        digitalWrite(TRACER, LOW);
        isLSTr = 0;
    }
}

void NightModeConnect() {
    if (Settings.isSoundModule && isSoundModule) {
        // writePCF8574(ADDR_SOUND_MODULE, Settings.SMConnectMagSound);
    }
    if (Settings.isLoad2 == 1) {
        switch (Settings.Load2Select) {
            case DELAFTERSHOTSEC:
                isLD2 = 1;
                load2Lastshot = millis();
                digitalWrite(SOLPIN2, HIGH);
                break;
            case DELAFTERSHOTMIN:
                isLD2 = 1;
                load2Lastshot = millis();
                digitalWrite(SOLPIN2, HIGH);
                break;
            case TRASHOP:
                isLD2 = 1;
                load2Lastshot = millis();
                analogWrite(SOLPIN2, map(Settings.load2PWMRab, 0, 100, 0, 255));
                break;
            case BUBEN:
                isLD2 = 1;
                load2Lastshot = millis();
                analogWrite(SOLPIN2, map(Settings.load2PWMRab, 0, 100, 0, 255));
                break;
            default:
                break;
                //
        }
    }

    if (Settings.isTracer == 1) {
        switch (Settings.Load3Select) {
            case DELAFTERSHOTSEC:
                isLSTr = 1;
                tracLastShot = millis();
                digitalWrite(TRACER, HIGH);
                break;
            case DELAFTERSHOTMIN:
                isLSTr = 1;
                tracLastShot = millis();
                digitalWrite(TRACER, HIGH);
                break;
            case TRASHOP:
                isLSTr = 1;
                tracLastShot = millis();
                analogWrite(TRACER, map(Settings.load3PWMRab, 0, 100, 0, 255));
                break;
            case BUBEN:
                isLSTr = 1;
                tracLastShot = millis();
                analogWrite(TRACER, map(Settings.load3PWMRab, 0, 100, 0, 255));
                break;
            default:
                break;
        }
    }
}

void CheckButtons() {
    triggerState = !digitalRead(TRIGPIN) ^ Settings.convTrig;
    autoModeState = !digitalRead(FIREMODESW) ^ Settings.convSel;
    if (Settings.isSWProgSafe && !Settings.isMagSensor) {
        safetyState = !digitalRead(PROGSAFE) ^ Settings.isConvSafe;
    } else {
        safetyState = false;
    }
    if (safetyState != isLastPosPred) {
        isLastPosPred = safetyState;
        if (isLastPosPred == true) {
            NightModeRelease();
        } else {
            NightModeConnect();
        }
    }
}

void runSolenoidSinus() {
    // Расчет параметров цикла
    cycleTime = Settings.shotTime + Settings.shotWait;
    if (cycleTime == 0) return;
    phaseShift = round(cycleTime / (float)solenoidCount);  // Округляем сдвиг

    unsigned long cycleStartTime = millis();
    unsigned long lastYieldTime = cycleStartTime;
    bool buttonReleased = false;
    unsigned long buttonReleaseTime = 0;

    // Массивы для отслеживания состояния каждого соленоида.
    // Выстрел списывается при начале импульса, а регистрируется
    // в статистике только после завершения импульса.
    bool previousState[3] = {false, false, false};
    bool currentState[3] = {false, false, false};
    bool shotAuthorized[3] = {false, false, false};

    // Основной рабочий цикл
    while (true) {
        unsigned long currentTime = millis();
        unsigned long timeSinceStart = currentTime - cycleStartTime;

        // Управление соленоидами с фазовым сдвигом
        for (int i = 0; i < solenoidCount; i++) {
            // Позиция соленоида в цикле с учетом фазового сдвига
            unsigned long solenoidTime = (timeSinceStart + i * phaseShift) % cycleTime;

            // Определяем текущее состояние
            previousState[i] = currentState[i];
            currentState[i] = (solenoidTime < Settings.shotTime);
            if (!previousState[i] && currentState[i]) {
                // Каждый ствол расходует один шар отдельно.
                // Если магазин пуст, этот импульс не запускаем.
                shotAuthorized[i] = MagazineStartShot();
                if (shotAuthorized[i]) {
                    switch (i) {
                        case 0: digitalWrite(SOLPIN, HIGH); break;
                        case 1: digitalWrite(SOLPIN2, HIGH); break;
                        case 2: digitalWrite(TRACER, HIGH); break;
                    }
                }
            } else if (previousState[i] && !currentState[i]) {
                // Завершение импульса — выключаем соответствующий выход.
                switch (i) {
                    case 0: digitalWrite(SOLPIN, LOW); break;
                    case 1: digitalWrite(SOLPIN2, LOW); break;
                    case 2: digitalWrite(TRACER, LOW); break;
                }
                if (shotAuthorized[i]) {
                    ActionFire();
                    shotAuthorized[i] = false;
                }
            }
        }

        // Проверка состояния кнопки
        triggerState = !digitalRead(TRIGPIN) ^ Settings.convTrig;

        if (!triggerState && !buttonReleased) {
            // Кнопка только что отпущена
            buttonReleased = true;
            buttonReleaseTime = currentTime;
        }

        // Условие выхода: кнопка отпущена и прошло полное время цикла
        if (buttonReleased && (currentTime - buttonReleaseTime >= cycleTime)) {
            break;
        }

        // Цикл не должен блокировать Soft WDT ESP8266 при удержании спуска.
        // yield() вызываем периодически, а WDT подкармливаем на каждой итерации,
        // чтобы не вносить лишнюю задержку в фазовое управление соленоидами.
        ESP.wdtFeed();
        if (currentTime - lastYieldTime >= 50) {
            yield();
            lastYieldTime = millis();
        }
    }

    // Выключаем все задействованные соленоиды
    digitalWrite(SOLPIN, LOW);
    digitalWrite(SOLPIN2, LOW);
    digitalWrite(TRACER, LOW);
}
