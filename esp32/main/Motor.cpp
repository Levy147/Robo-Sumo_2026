#include "Motor.h"

Motor::Motor(uint8_t pinEn, uint8_t pinIn1, uint8_t pinIn2, const char* name)
    : _pinEn(pinEn), _pinIn1(pinIn1), _pinIn2(pinIn2),
      _speed(0), _moving(false), _name(name) {}

void Motor::begin() {
    pinMode(_pinEn, OUTPUT);
    pinMode(_pinIn1, OUTPUT);
    pinMode(_pinIn2, OUTPUT);
    stop();
}

void Motor::forward(uint8_t speed) {
    setDirection(true);
    analogWrite(_pinEn, speed);
    _speed = speed;
    _moving = (speed > 0);
}

void Motor::reverse(uint8_t speed) {
    setDirection(false);
    analogWrite(_pinEn, speed);
    _speed = speed;
    _moving = (speed > 0);
}

void Motor::stop() {
    digitalWrite(_pinIn1, LOW);
    digitalWrite(_pinIn2, LOW);
    analogWrite(_pinEn, 0);
    _speed = 0;
    _moving = false;
}

void Motor::brake() {
    digitalWrite(_pinIn1, HIGH);
    digitalWrite(_pinIn2, HIGH);
    analogWrite(_pinEn, 0);
    _speed = 0;
    _moving = false;
}

uint8_t Motor::getSpeed() const {
    return _speed;
}

bool Motor::isMoving() const {
    return _moving;
}

const char* Motor::getName() const {
    return _name;
}

void Motor::setDirection(bool fwd) {
    digitalWrite(_pinIn1, fwd ? HIGH : LOW);
    digitalWrite(_pinIn2, fwd ? LOW : HIGH);
}
