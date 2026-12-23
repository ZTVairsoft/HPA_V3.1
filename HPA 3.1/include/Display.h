#ifndef DISPLAY_H
#define DISPLAY_H

#include <U8g2lib.h>
#include <Wire.h>

// Режимы отображения
enum DisplayMode {
    DISPLAY_MAIN = 0,        // Основной: настрел, батарея, режим, магазин, предохранитель
    DISPLAY_MINIMAL = 1,     // Минимальный: только настрел и батарея
    DISPLAY_STATS = 2,       // Статистика: общий настрел, сбрасываемый, время работы
    DISPLAY_BULLETS_ONLY = 3 // Только шары
};

// Инициализация дисплея
void DisplayInit();

// Обновление дисплея (вызывается после каждого выстрела)
void DisplayUpdate();

// Периодический вызов в loop для работы мигания
void DisplayTick();

// Установка режима экрана
void DisplaySetMode(uint8_t mode);

// Получение текущего режима
uint8_t DisplayGetMode();

#endif // DISPLAY_H