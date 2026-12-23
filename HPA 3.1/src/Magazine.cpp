#include <Arduino.h>

#include "Magazine.h"
#include "Config.h"
#include "Types.h"
#include "Z_Settings.h"

namespace {
constexpr unsigned long SENSOR_DEBOUNCE_MS = 40;

bool sensorInitialized = false;
bool sensorEnabled = false;
bool stableSensorState = false;
bool candidateSensorState = false;
bool transitionPending = false;
unsigned long candidateSince = 0;
int previousCapacity = -1;

bool magazineFeatureEnabled() {
    return Settings.isSWProgSafe && Settings.isMagSensor &&
           (Settings.Mode == AUTOMODE ||
            Settings.Mode == CQBMODE ||
            Settings.Mode == SNIPERMODE);
}

int magazineCapacity() {
    return constrain(Settings.bulletsInMag, 1, 60);
}

bool readMagazineSensor() {
    bool state = digitalRead(PROGSAFE) == HIGH;
    if (Settings.isMagSensorInvert) state = !state;
    return state;  // true = магазин установлен
}

void applySensorState(bool present) {
    stableSensorState = present;
    magazinePresent = present;

    if (present) {
        MagazineReload();
    } else {
        // При снятии магазина доступен только один уже досланный шар,
        // если в магазине ещё оставались шары.
        chamberedRound = bulletsRemaining > 0;
        bulletsRemaining = 0;
    }
}

void initializeSensorState() {
    const bool present = readMagazineSensor();
    stableSensorState = present;
    candidateSensorState = present;
    transitionPending = false;
    magazinePresent = present;
    bulletsRemaining = present ? magazineCapacity() : 0;
    chamberedRound = false;
    previousCapacity = magazineCapacity();
    candidateSince = millis();
    sensorInitialized = true;
}
}  // namespace

void MagazineInit() {
    // Настраиваем D3 в соответствии с его выбранным назначением.
    // В режиме датчика магазина используется внутренняя подтяжка;
    // в режиме электронного предохранителя сохраняем прежний INPUT.
    if (Settings.isSWProgSafe && Settings.isMagSensor) {
        pinMode(PROGSAFE, INPUT);       // Исправить потом
    } else if (Settings.isSWProgSafe) {
        pinMode(PROGSAFE, INPUT);
    }

    sensorEnabled = magazineFeatureEnabled();
    if (sensorEnabled) {
        initializeSensorState();
    } else {
        sensorInitialized = false;
        magazinePresent = false;
        bulletsRemaining = 0;
        chamberedRound = false;
    }
}

void MagazineUpdate() {
    const bool enabled = magazineFeatureEnabled();

    if (!enabled) {
        sensorEnabled = false;
        sensorInitialized = false;
        magazinePresent = false;
        bulletsRemaining = 0;
        chamberedRound = false;
        return;
    }

    if (!sensorEnabled || !sensorInitialized) {
        sensorEnabled = true;
        pinMode(PROGSAFE, INPUT_PULLUP);
        initializeSensorState();
        return;
    }

    const int capacity = magazineCapacity();
    if (capacity != previousCapacity) {
        previousCapacity = capacity;
        if (magazinePresent) {
            bulletsRemaining = capacity;
        }
    }

    const bool currentState = readMagazineSensor();
    if (currentState != stableSensorState) {
        if (!transitionPending || currentState != candidateSensorState) {
            candidateSensorState = currentState;
            candidateSince = millis();
            transitionPending = true;
        } else if (millis() - candidateSince >= SENSOR_DEBOUNCE_MS) {
            transitionPending = false;
            applySensorState(candidateSensorState);
        }
    } else {
        transitionPending = false;
        candidateSensorState = stableSensorState;
    }
}

bool MagazineCanShoot() {
    if (!magazineFeatureEnabled()) return true;
    MagazineUpdate();
    if (transitionPending) return false;
    if (magazinePresent) return bulletsRemaining > 0;
    return chamberedRound;
}

bool MagazineStartShot() {
    if (!magazineFeatureEnabled()) return true;

    MagazineUpdate();
    // Не блокируем основной цикл ожиданием окончания дребезга.
    // Пока состояние датчика не подтверждено, новый выстрел запрещён.
    if (transitionPending) return false;

    if (!MagazineCanShoot()) return false;

    if (magazinePresent) {
        --bulletsRemaining;
		Serial.println(bulletsRemaining);
    } else if (chamberedRound) {
        chamberedRound = false;
    } else {
        return false;
    }

    return true;
}

void MagazineReload() {
    if (magazinePresent) {
        bulletsRemaining = magazineCapacity();
        Serial.println(bulletsRemaining);
    } else {
        bulletsRemaining = 0;
    }
    chamberedRound = false;
}
