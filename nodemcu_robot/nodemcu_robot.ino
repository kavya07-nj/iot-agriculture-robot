
// SMART AGRICULTURE ROBOT
// ESP8266 NODEMCU CODE

#define IN1 D1
#define IN2 D2
#define IN3 D8
#define IN4 D0

#define RAIN_SENSOR D5
#define DHTPIN D6
#define GAS_SENSOR D7

#define SOIL_SENSOR A0
#define BLYNK_TEMPLATE_ID "TMPL3tUSA_KGN"
#define BLYNK_TEMPLATE_NAME "multipurpose agricultural robot"
 

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#include <Servo.h>

// Blynk token and Wi-Fi details are kept in secrets.h (not uploaded)
#include "secrets.h"

#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

BlynkTimer timer;

Servo seedServo;

bool seedMode = false;
bool testingMode = false;

unsigned long previousMillis = 0;

// ---------------- MOTOR FUNCTIONS ----------------

void stopRobot()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forwardRobot()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backwardRobot()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void leftRobot()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void rightRobot()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ---------------- SENSOR READINGS ----------------

void sensorReadings()
{
  int soil = analogRead(SOIL_SENSOR);

  int rain = digitalRead(RAIN_SENSOR);

  int gas = digitalRead(GAS_SENSOR);

  float temp = dht.readTemperature();

  float hum = dht.readHumidity();

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, hum);
  Blynk.virtualWrite(V2, soil);

  String gasStatus;

  if(gas == LOW)
  {
    gasStatus = "GAS";
  }
  else
  {
    gasStatus = "OK";
  }

  Serial.print("TEMP:");
  Serial.print(temp);

  Serial.print(",HUM:");
  Serial.println(hum);

  Serial.print("SOIL:");
  Serial.print(soil);

  Serial.print(",GAS:");
  Serial.println(gasStatus);
}
// ---------------- BLYNK BUTTONS ----------------

BLYNK_WRITE(V3)
{
  int value = param.asInt();

  if(value == 1 && seedMode == false)
  {
    forwardRobot();
  }
  else
  {
    stopRobot();
  }
}

BLYNK_WRITE(V4)
{
  int value = param.asInt();

  if(value == 1 && seedMode == false)
  {
    backwardRobot();
  }
  else
  {
    stopRobot();
  }
}

BLYNK_WRITE(V5)
{
  int value = param.asInt();

  if(value == 1 && seedMode == false)
  {
    leftRobot();
  }
  else
  {
    stopRobot();
  }
}

BLYNK_WRITE(V6)
{
  int value = param.asInt();

  if(value == 1 && seedMode == false)
  {
    rightRobot();
  }
  else
  {
    stopRobot();
  }
}
BLYNK_WRITE(V7)
{
  int value = param.asInt();

  int rain = digitalRead(RAIN_SENSOR);

  if(value == 1)
  {
    if(rain == HIGH)
    {
      Serial.println("PUMPON");
    }
    else
    {
      Serial.println("PUMPOFF");
    }
  }
  else
  {
    Serial.println("PUMPOFF");
  }
}

BLYNK_WRITE(V8)
{
  int value = param.asInt();

  if(value == 1)
  {
    testingMode = true;
  }
  else
  {
    testingMode = false;
  }
}

BLYNK_WRITE(V9)
{
  int value = param.asInt();

  if(value == 1)
  {
    stopRobot();
  }
}

BLYNK_WRITE(V10)
{
  int value = param.asInt();

  if(value == 1)
  {
    seedMode = true;
  }
  else
  {
    seedMode = false;
    stopRobot();
  }
}

void autoSeedSowing()
{
  if(seedMode == true)
  {
    unsigned long currentMillis = millis();

    forwardRobot();

    if(currentMillis - previousMillis >= 3000)
    {
      stopRobot();

      delay(500);

      seedServo.write(90);

      delay(1000);

      seedServo.write(0);

      delay(1000);

      previousMillis = currentMillis;
    }
  }
}

void setup()
{
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(RAIN_SENSOR, INPUT);

  pinMode(GAS_SENSOR, INPUT);

  dht.begin();

  seedServo.attach(D4);
  seedServo.write(0);

  Blynk.begin(auth, ssid, pass);

}

void loop()
{
  Blynk.run();
  timer.run();

  autoSeedSowing();

  if(testingMode == true)
  {
    sensorReadings();
    delay(2000);
  }
}


