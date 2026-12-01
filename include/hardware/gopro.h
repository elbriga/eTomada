#pragma once
#include "hardwareProfile.h"

// grow
const HardwareProfile hardwareProfile = {
    .modelo = "R1V1",
    .board = "esp32-c3-devkitm-1",
    .led = {
        .pino = 8,
        .invertido = false,
        .rgb = true,
    },
    .reles = {
        {1, false},
        {255, false},
    },
    .sensores = {
        {"", 255}, // FIM
    },
    .botoes = {
        {255}, // FIM
    },
    .umidificador = {.onPin = 255},
    .mic = {.sckPin = 255},
    .servos = {0, 255},
};
