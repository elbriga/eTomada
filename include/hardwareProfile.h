#pragma once

#include "rele.h"
#include "sensor.h"
#include "botao.h"
#include "servo-hw.h"

typedef struct
{
    int pino;
    bool invertido;
    bool rgb;
} LedHW;

typedef struct
{
    int pino;
    bool invertido;
} ReleHW;

typedef struct
{
    const char *sensorID;
    int pino;
} SensorHW;

typedef struct
{
    int pino;
} BotaoHW;

typedef struct
{
    int onPin;
    int umidPin;
    int fanPin;
} UmidificadorHW;

typedef struct
{
    int sckPin;
    int wsPin;
    int sdPin;
} MicHW;

typedef struct
{
    int pino;
} ServoHW;

typedef struct
{
    const char *modelo; // Modelo do eTomada - config de reles, sensores e botoes
    const char *board;  // board do esp
    LedHW led;
    ReleHW reles[MAX_RELES];
    SensorHW sensores[MAX_SENSORES];
    BotaoHW botoes[MAX_BOTOES];
    UmidificadorHW umidificador; // se onPin != 255 && umidPin != 255 => eTomada Umidificador!
    MicHW mic;                   // se sckPin != 255 => MIC!
    ServoHW servos[MAX_SERVOS_ET];
} HardwareProfile;

#ifdef HW_LOLIN
#include "hardware/lolin.h"
#elif defined(HW_MIC)
#include "hardware/mic.h"
#elif defined(HW_DEV)
#include "hardware/dev.h"
#elif defined(HW_TERRARIO)
#include "hardware/terrario.h"
#elif defined(HW_UMIDFANVALVE)
#include "hardware/umidFanValve.h"
#elif defined(HW_UMIDTERRARIO)
#include "hardware/umidTerrario.h"
#elif defined(HW_TELA)
#include "hardware/tela.h"
#elif defined(HW_GROW)
#include "hardware/grow.h"
#elif defined(HW_GOPRO)
#include "hardware/gopro.h"
#else
#error "Nenhum Hardware Profile definido."
#endif
