#pragma once
#include "hardwareProfile.h"

const HardwareProfile hardwareProfile = {
    .modelo = "R6S4B1",
    .board = "lolin32",
    .led = {
        .pino = 25,
        .invertido = false,
        .rgb = false,
    },
    .reles = {
        {16, false},
        {13, false},
        {0, false},
        {12, false},
        {14, false},
        {2, false},
        {255, false},
    },
    .sensores = {
        {"AHT10t", 0},
        {"AHT10u", 0},
        {"BH1750", 0},
        {"ACS712", 39},
    },
    .botoes = {
        {15},
        {255}, // FIM
    },
    .umidificador = {.onPin = 255},
    .mic = {.sckPin = 255},
    .servos = {255},
};
