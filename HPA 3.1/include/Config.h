#pragma once

#define ADDR_SOUND_MODULE 0x27  // Адрес звукового модуля

#define PROGSAFE D3    // Пин программного предохранителя (ошибка если будет нажат при старте)
#define FIREMODESW D4  // Переключатель режимов огня (ошибка если будет нажат при старте)
#define SOLPIN D5      // пин соленоида основного
#define SOLPIN2 D6     // пин соленоида 2
#define TRIGPIN D7     // пин спускового крючка
#define TRACER D8      // Пин для подключения дополнительной нагрузки (трассерка или бубен)
#define PEREFER D0     // пин отключения периферии, низкий уровень отключает периферию
// #define analogPin A0   //разъем для замера напряжения на батарее

#define AUTOMODE 0        // РЕЖИМ АВТОМАТА
#define SNIPERMODE 1      // РЕЖИМ СНАЙПЕРСКИЙ
#define CQBMODE 2         // CQB РЕЖИМ
#define MACHINEGUNMODE 3  // РЕЖИМ ПУЛЕМЕТА

#define SEMI 1  // одиночка
#define AUTO 2  // очередь

// выбор платы
#define CUSTOMGUN 0  // кастоный привод с включенными всеми настройками
#define M4 1         // Универсальная плата для M4 (Gearbox V2)
#define AK 2         // Универсальная плата для AK (Gearbox V3)
#define M4A 3        // Arcturus M4 серии ME (Gearbox V2)
#define KAC 4        // KAC Stoner LMG Classic Army

// Выбор системы
#define SSOL 0             // Односолиноидная система
#define DSOL 1             // Двухсоленоидная система
#define DOUBLEBURREL 2     // Двойной ствол, стрельба ведется из одного или другого по переключению переключателя огня
#define NONSINGLESYSTEM 3  // многоствольная система

// Тип работы нагрузки
#define NOPE 0             // ничего не делаем
#define JUSTON 1           // тупо включается и работает всё время
#define DELAFTERSHOTSEC 2  // включается и выключается с задержкой после выстрела в секундах
#define DELAFTERSHOTMIN 3  // включается и выключается с задержкой после выстрела в минутах
#define TRASHOP 4          // управление ШИМ алгоритм для трассерки
#define BUBEN 5            // управление ШИМ алгоритм для бубна с мотором

#define TWOBURREL 0    // 2 ствола на пулемете
#define THREEBURREL 1  // 3 ствола на пулемете

#define SINUS 0     // стрельба последовательная как синусоида в 3-х фазной цепи
#define TOGETHER 1  // стрельба из всех стволов одновременно

#define LIGHTSLEEPTIME 20000  // 20 секунд до ухода в легкий сон

#define HISTORY_SIZE 10  // объем памяти истории

// версия платы
#define MODEL 1  // 0 - 3.0
                 // 1 - 3.1
