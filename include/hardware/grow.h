#pragma once
#include "hardwareProfile.h"

// grow
const HardwareProfile hardwareProfile = {
    .modelo = "R8S3",
    .board = "esp32-c3-devkitm-1",
    .led = {
        .pino = 8,
        .invertido = false,
        .rgb = true,
    },
    .reles = {
        {3, false},
        {2, false},
        {1, false},
        {0, false},
        {10, false},
        {7, false},
        {6, false},
        {5, false},
        // {255, false},
    },
    .sensores = {
        {"AHT10t", 0},
        {"AHT10u", 0},
        {"ACS712", 4},
        {"", 255}, // FIM
    },
    .botoes = {
        {255}, // FIM
    },
    .umidificador = {.onPin = 255},
    .mic = {.sckPin = 255},
    .servos = {255},
};
