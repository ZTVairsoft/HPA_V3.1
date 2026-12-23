#include "Display.h"

#include "Magazine.h"
#include "Types.h"
#include "Z_Settings.h"
#include "logobitmap.h"

// Используем шрифты с поддержкой кириллицы
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

static unsigned long lastBlinkTime = 0;
static bool blinkState = true;
static const unsigned long BLINK_INTERVAL = 500;

static unsigned long lastDisplayUpdate = 0;
static const unsigned long DISPLAY_UPDATE_INTERVAL = 100;

static uint32_t displaySig = 0xFFFFFFFF;

bool shouldBlink() {
    if (!Settings.isMagSensor) return false;
    if (!magazinePresent && !chamberedRound) {
        return true;
    }
    if (magazinePresent && bulletsRemaining < 5 && bulletsRemaining > 0) {
        return true;
    }
    return false;
}

void updateBlinkState() {
    if (shouldBlink()) {
        unsigned long currentTime = millis();
        if (currentTime - lastBlinkTime >= BLINK_INTERVAL) {
            blinkState = !blinkState;
            lastBlinkTime = currentTime;
        }
    } else {
        blinkState = true;
    }
}

void drawWifiIcon(int x, int y, bool active) {
    u8g2.setFont(u8g2_font_open_iconic_all_1x_t);
    if (active) {
        u8g2.setDrawColor(1);  // белый
    } else {
        u8g2.setDrawColor(0);  // чёрный (или можно не рисовать)
    }
    u8g2.setCursor(x, y);
    u8g2.print("\u00f7");  // символ Wi-Fi в этом шрифте
    u8g2.setDrawColor(1);  // вернуть цвет по умолчанию
}

void getBulletsText(char* buffer, size_t bufferSize) {
    if (!Settings.isMagSensor) {
        snprintf(buffer, bufferSize, "%lu", WR.sessionHistory[WR.historyHead]);
    } else {
        if (!magazinePresent) {
            if (chamberedRound) {
                snprintf(buffer, bufferSize, "1");
            } else {
                snprintf(buffer, bufferSize, "X");
            }
        } else {
            if (bulletsRemaining == 0) {
                snprintf(buffer, bufferSize, "0");
            } else {
                snprintf(buffer, bufferSize, "%d", bulletsRemaining);
            }
        }
    }
}

const char* getFireModeName() {
    switch (Settings.Mode) {
        case 0: return "Автомат";
        case 1: return "Снайпер";
        case 2: return "CQB";
        case 3: return "Пулемет";
        default: return "???";
    }
}

void drawMainScreen() {
    

    if (blinkState) {
        char bulletsText[8];
        getBulletsText(bulletsText, sizeof(bulletsText));

        u8g2.setFont(u8g2_font_fub20_tf);
        int textWidth = u8g2.getStrWidth(bulletsText);
        u8g2.drawStr(64 - textWidth / 2, 35, bulletsText);
    }

    if (!isWiFiFlag) drawWifiIcon(73, 10, true);

    // Используем шрифт с кириллицей
    u8g2.setFont(u8g2_font_6x12_t_cyrillic);

    char sessionText[32];
    snprintf(sessionText, sizeof(sessionText), "Игра: %lu", WR.sessionHistory[WR.historyHead]);
    u8g2.drawUTF8(0, 10, sessionText);

    char batText[16];
    snprintf(batText, sizeof(batText), "Б: %d%%", (int)procVol);
    u8g2.drawUTF8(85, 10, batText);

    const char* magText = magazinePresent ? "МАГ:ОК" : "МАГ:Х";
    u8g2.drawUTF8(0, 50, magText);

    u8g2.drawUTF8(0, 62, getFireModeName());

    const char* safeText = safetyState ? "ПРЕД:ВКЛ" : "ПРЕД:ВЫКЛ";
    u8g2.drawUTF8(80, 62, safeText);
}

void drawMinimalScreen() {
    

    if (blinkState) {
        char bulletsText[8];
        getBulletsText(bulletsText, sizeof(bulletsText));

        u8g2.setFont(u8g2_font_fub42_tf);
        int textWidth = u8g2.getStrWidth(bulletsText);
        u8g2.drawStr(64 - textWidth / 2, 48, bulletsText);
    }

    if (!isWiFiFlag) drawWifiIcon(0, 10, true);

    u8g2.setFont(u8g2_font_6x12_t_cyrillic);

    char sessionText[32];
    snprintf(sessionText, sizeof(sessionText), "Старт: %lu", WR.sessionHistory[WR.historyHead]);
    u8g2.drawUTF8(0, 62, sessionText);

    char batText[16];
    snprintf(batText, sizeof(batText), "Б: %d%%", (int)procVol);
    u8g2.drawUTF8(75, 62, batText);
}

void drawStatsScreen() {
    

    if (blinkState) {
        char bulletsText[8];
        getBulletsText(bulletsText, sizeof(bulletsText));

        u8g2.setFont(u8g2_font_fub35_tf);
        int textWidth = u8g2.getStrWidth(bulletsText);
        u8g2.drawStr(64 - textWidth / 2, 38, bulletsText);
    }

    u8g2.setFont(u8g2_font_6x12_t_cyrillic);

    char totalText[32];
    snprintf(totalText, sizeof(totalText), "Общее: %lu", WR.shotCount);
    u8g2.drawUTF8(0, 50, totalText);

    if (!isWiFiFlag) drawWifiIcon(114, 50, true);

    u8g2.setFont(u8g2_font_6x12_t_cyrillic);

    char resetText[32];
    snprintf(resetText, sizeof(resetText), "Сброш.: %lu", WR.shotCountResettable);
    u8g2.drawUTF8(0, 62, resetText);

    unsigned long workMinutes = (millis() - lastShot) / 60000;
    char timeText[32];
    snprintf(timeText, sizeof(timeText), "Вр: %lu м", workMinutes);
    u8g2.drawUTF8(70, 62, timeText);
}

void drawBulletsOnlyScreen() {
    

    if (blinkState) {
        char bulletsText[8];
        getBulletsText(bulletsText, sizeof(bulletsText));

        u8g2.setFont(u8g2_font_fub49_tn);
        int textWidth = u8g2.getStrWidth(bulletsText);
        u8g2.drawStr(64 - textWidth / 2, 57, bulletsText);
    }
}

void DisplayInit() {
    u8g2.begin();
    u8g2.setBusClock(400000);
    u8g2.clearDisplay();
    u8g2.drawXBMP(0, 0, 128, 64, logobitmap);
    u8g2.sendBuffer();
    delay(1500);
    u8g2.enableUTF8Print();
    u8g2.setFont(u8g2_font_6x12_tr);
}

void DisplayUpdate() {
    u8g2.clearBuffer();

    switch (Settings.screenMode) {
        case DISPLAY_MAIN:
            drawMainScreen();
            break;
        case DISPLAY_MINIMAL:
            drawMinimalScreen();
            break;
        case DISPLAY_STATS:
            drawStatsScreen();
            break;
        case DISPLAY_BULLETS_ONLY:
            drawBulletsOnlyScreen();
            break;
        default:
            drawMainScreen();
            break;
    }

    u8g2.sendBuffer();
}

static uint32_t calcDisplaySig() {
    uint32_t h = 2166136261UL;
    auto add = [&h](uint32_t v) { h = (h ^ v) * 16777619UL; };
    add(bulletsRemaining);
    add(magazinePresent);
    add(chamberedRound);
    add((uint32_t)procVol);
    add(Settings.screenMode);
    add(Settings.Mode);
    add(safetyState);
    add(isWiFiFlag);
    add(blinkState);
    add(WR.sessionHistory[WR.historyHead]);
    add(WR.shotCount);
    add(WR.shotCountResettable);
    add(millis() / 60000UL);  // для экрана статистики
    return h;
}

void DisplayTick() {
    updateBlinkState();
    // пока веб активен (isWiFiFlag == false) — режем частоту в 5 раз
    const unsigned long interval = isWiFiFlag ? 200 : 1000;
    unsigned long now = millis();
    if (now - lastDisplayUpdate < interval) return;
    lastDisplayUpdate = now;

    uint32_t sig = calcDisplaySig();
    if (sig == displaySig) return;  // нечего менять — не трогаем I2C
    displaySig = sig;
    DisplayUpdate();
}

void DisplaySetMode(uint8_t mode) {
    if (mode <= DISPLAY_BULLETS_ONLY) {
        Settings.screenMode = mode;
        DisplayUpdate();
    }
}

uint8_t DisplayGetMode() {
    return Settings.screenMode;
}