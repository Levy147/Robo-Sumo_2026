#include <Servo.h>

Servo radarServo;
Servo servoReciclable;
Servo servoNoReciclable;

const int sensorPin = 22;
const int PIN_RECICLABLE = 30;
const int PIN_NO_RECICLABLE = 31;

const int ANG_CERRADO = 65;
const int ANG_ABIERTO = 5;

int distanciaObjetos[181];

void setup() {
  Serial.begin(115200);

  radarServo.attach(9);
  servoReciclable.attach(PIN_RECICLABLE);
  servoNoReciclable.attach(PIN_NO_RECICLABLE);

  servoReciclable.write(ANG_CERRADO);
  servoNoReciclable.write(ANG_CERRADO);
  delay(500);

  radarServo.write(90);
  delay(500);
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'R') {
      activarServo(servoReciclable);
    } else if (cmd == 'N') {
      activarServo(servoNoReciclable);
    }
  }

  barridoRadar();
}

void barridoRadar() {
  for (int i = 0; i <= 180; i++) {
    radarServo.write(i);
    delay(19);
    int dist = calcularDistancia();
    distanciaObjetos[i] = dist;
    Serial.print(i);
    Serial.print(",");
    Serial.print(dist);
    Serial.print(".");

    if (Serial.available() > 0) {
      char cmd = Serial.read();
      if (cmd == 'R') activarServo(servoReciclable);
      else if (cmd == 'N') activarServo(servoNoReciclable);
    }
  }
  for (int i = 180; i >= 0; i--) {
    radarServo.write(i);
    delay(19);
    int dist = calcularDistancia();
    distanciaObjetos[i] = dist;
    Serial.print(i);
    Serial.print(",");
    Serial.print(dist);
    Serial.print(".");

    if (Serial.available() > 0) {
      char cmd = Serial.read();
      if (cmd == 'R') activarServo(servoReciclable);
      else if (cmd == 'N') activarServo(servoNoReciclable);
    }
  }
}

int calcularDistancia() {
  pinMode(sensorPin, OUTPUT);
  digitalWrite(sensorPin, LOW);
  delayMicroseconds(2);
  digitalWrite(sensorPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensorPin, LOW);
  pinMode(sensorPin, INPUT);
  long duration = pulseIn(sensorPin, HIGH, 60000);
  if (duration == 0) return 400;
  return duration * 0.034 / 2;
}

void activarServo(Servo &s) {
  s.write(ANG_ABIERTO);
  delay(1000);
  s.write(ANG_CERRADO);
  delay(300);
  s.write(ANG_CERRADO);
  delay(100);
}
