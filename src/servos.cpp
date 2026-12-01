#include <Arduino.h>
#include <Servo.h>

#include "eTomada.h"
#include "hardwareProfile.h"
#include "servo-hw.h"
#include "loga.h"
#include "http.h"
#include "mutex.h"
#include "recurso.h"
#include "eventos.h"
#include "util.h"

// Função de log para esta modulo
#define logaM(nivel, fmt, ...) loga("SERVO", nivel, fmt, ##__VA_ARGS__)

// Hardware Profile - um para cada placa
extern const HardwareProfile hardwareProfile;

#define SERVO_IDLE 74
#define SERVO_PRESS 50

static ServoET *servos = NULL;
static int boardServoCount = 0;

void servosInit()
{
  logaM(LOG_NORMAL, "Inicializando Servos Locais");

  // Verificar quantos servos temos
  boardServoCount = 0;
  for (int s = 0; s < MAX_SERVOS_ET; s++)
  {
    ServoHW sHW = hardwareProfile.servos[s];
    if (sHW.pino == 255)
      break;
    boardServoCount++;
  }

  servos = new ServoET[boardServoCount]();
  if (!servos)
    utilDIE("Nao foi possivel alocar memoria para servos");

  int totServos = servosGetCount();
  for (int s = 1; s <= totServos; s++)
  {
    ServoET *servo = servoGet(s);
    servo->num = s;

    ServoHW sHW = hardwareProfile.servos[s - 1];

    servo->pino = sHW.pino;

    servo->srv.attach(servo->pino);
    servo->srv.write(SERVO_IDLE);

    servo->posicao = 0;
  }
}

int servosGetCount()
{
  return boardServoCount;
}

ServoET *servoGet(int num)
{
  return (num > 0 && num <= servosGetCount())
             ? &servos[num - 1]
             : NULL;
}

JsonDocument servoGetJSONDoc(Recurso *r, bool full)
{
  JsonDocument doc;
  ServoET *s = r->servo;
  if (!s)
    return doc;

  doc["num"] = s->num;
  if (full)
  {
    doc["pino"] = s->pino;
    doc["posicao"] = s->posicao;
  }

  return doc;
}

static void servoPressTask(void *params);
struct ServoPressArgs
{
  int numServo;
  int segundos;
};

bool servoPress(Recurso *r, int segundos, String &msgOut)
{
  if (r->tipo != RECURSO_SERVO)
  {
    msgOut = "Recurso nao eh SERVO!";
    return false;
  }

  ServoET *servo = r->servo;
  if (!servo->srv.attached())
  {
    msgOut = "SERVO nao attached";
    return false;
  }

  msgOut = "Servo[" + String(servo->num) + "] > PRESS [" + String(segundos) + "]";
  logaM(LOG_NORMAL, "%s", msgOut.c_str());

  ServoPressArgs *args = new ServoPressArgs{
      servo->num,
      segundos,
  };
  if (xTaskCreate(
          servoPressTask,
          "servoPressTask",
          4096,
          args,
          1,
          nullptr) != pdPASS)
  {
    delete args;

    msgOut = "Erro ao criar task PRESS";
    return false;
  }

  return true;
}

static void servoSetPosicao(ServoET *servo, int posicao)
{
  if (posicao < 0 || posicao > 180)
  {
    logaM(LOG_AVISO, "Posicao invalida para SERVO[%d]: %d", servo->num, posicao);
    return;
  }

  servo->srv.write(posicao);
  servo->posicao = posicao;
}

static void servoPressTask(void *params)
{
  ServoPressArgs *args = static_cast<ServoPressArgs *>(params);

  int numServo = args->numServo;
  int segundos = args->segundos;
  delete args;

  ServoET *servo = servoGet(numServo);
  if (servo)
  {
    servoSetPosicao(servo, SERVO_IDLE);
    vTaskDelay(pdMS_TO_TICKS(50));

    servoSetPosicao(servo, SERVO_PRESS);
    vTaskDelay(pdMS_TO_TICKS(segundos * 1000));

    servoSetPosicao(servo, SERVO_IDLE);
  }
  else
    logaM(LOG_AVISO, "Servo sumiu!");

  vTaskDelete(nullptr);
}