#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <Servo.h>

struct Recurso; // Forward declaration

#define MAX_SERVOS_ET 4

struct ServoET
{
    int num;
    int pino;

    uint32_t posicao;
    Servo srv;
};

void servosInit();
int servosGetCount();
ServoET *servoGet(int numServo);

JsonDocument servoGetJSONDoc(Recurso *r, bool full);

bool servoPress(Recurso *r, int segundos, String &msgOut);
