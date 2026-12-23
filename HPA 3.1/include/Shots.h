#pragma once

#include <Arduino.h>

void FireSolenoid();
void WaitForTriggerRelease();
void PerformShot();
void setSolenoid1(bool state);
void setSolenoid2(bool state);
void ActionFire();
void ActionTrac();
void NO_NIN_0();
void NO_IN_OK();
void NO_IN_ON();
void DoubleSolenoidCycle(uint8_t p1, uint8_t p2, uint8_t p3);
void AutoShot();
void DoubleShot();
void SingleShot();
void ShortShot();
void SwModeSingleDoubleSolenoid();
void NightModeRelease();
void NightModeConnect();
void CheckButtons();
void runSolenoidSinus();
void registerShot();    // регистрация выстрелов
void resetThirdCounter();   // сброс 3 счетчика по кнопке