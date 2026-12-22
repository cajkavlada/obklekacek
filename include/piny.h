#pragma once

#include <stdint.h>

// Jediné místo s mapováním pinů pro oba režimy.
// Zdůvodnění: issue #2 a research/rozlozeni-pinu.md (větev research/rozlozeni-pinu).

constexpr uint8_t POCET_SAD = 2;
constexpr uint8_t MAX_PUKU_BAREVNY = 7;
constexpr uint8_t MAX_PUKU_JEDNOBAREVNY = 5;

// Tlačítka spínají proti GND. První index je sada (0 = A, 1 = B), druhý puk.
// Jednobarevný režim používá z každé sady jen prvních MAX_PUKU_JEDNOBAREVNY.
// GPIO 34, 35, 36 a 39 nemají vnitřní pull-up a potřebují odpor 10 kΩ na 3V3.
constexpr uint8_t PINY_TLACITEK[POCET_SAD][MAX_PUKU_BAREVNY] = {
    {32, 33, 25, 26, 27, 35, 36},
    {14, 13, 4, 15, 34, 39, 12},
};

// LED puků, jen jednobarevný režim.
// GPIO 12 je tu výstup (LED B5), v barevném režimu je to tlačítko B7.
// Na GPIO 12 nikdy nedávat externí pull-up, ESP32 by nenaběhlo.
constexpr uint8_t PINY_LED[POCET_SAD][MAX_PUKU_JEDNOBAREVNY] = {
    {23, 22, 21, 19, 18},
    {5, 17, 16, 2, 12},
};

// Data pásku WS2812B, jen barevný režim. Stejný pin jako LED A1.
constexpr uint8_t PIN_WS2812B = 23;
