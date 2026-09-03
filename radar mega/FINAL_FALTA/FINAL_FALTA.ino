#include <Servo.h>

const int sensorPin = 22;
Servo myServo;

void setup() {
  Serial.begin(9600);
  myServo.attach(9);
  myServo.write(90);
  delay(500);
}

void loop() {
  for (int i = 0; i <= 180; i++) {
    myServo.write(i);
    delay(30);
    Serial.print(i);
    Serial.print(",");
    Serial.print(calculateDistance());
    Serial.print(".");
  }
  for (int i = 180; i > 0; i--) {
    myServo.write(i);
    delay(30);
    Serial.print(i);
    Serial.print(",");
    Serial.print(calculateDistance());
    Serial.print(".");
  }
}

int calculateDistance() {
  pinMode(sensorPin, OUTPUT);
  digitalWrite(sensorPin, LOW);
  delayMicroseconds(2);
  digitalWrite(sensorPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensorPin, LOW);
  pinMode(sensorPin, INPUT);
  long duration = pulseIn(sensorPin, HIGH);
  if (duration == 0) return 400;
  return duration * 0.034 / 2;
}
