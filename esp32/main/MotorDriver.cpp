#include "MotorDriver.h"
#include "Config.h"

MotorDriver::MotorDriver()
    : _motorA(MOTOR_A_ENA, MOTOR_A_IN1, MOTOR_A_IN2, "MotorA"),
      _motorB(MOTOR_B_ENB, MOTOR_B_IN3, MOTOR_B_IN4, "MotorB") {}

void MotorDriver::begin() {
    _motorA.begin();
    _motorB.begin();
}

void MotorDriver::moveForward(uint8_t speed) {
    _motorA.forward(speed);
    _motorB.forward(speed);
}

void MotorDriver::moveBackward(uint8_t speed) {
    _motorA.reverse(speed);
    _motorB.reverse(speed);
}

void MotorDriver::turnLeft(uint8_t speed) {
    _motorA.reverse(speed);
    _motorB.forward(speed);
}

void MotorDriver::turnRight(uint8_t speed) {
    _motorA.forward(speed);
    _motorB.reverse(speed);
}

void MotorDriver::pivotLeft(uint8_t speed) {
    _motorA.stop();
    _motorB.forward(speed);
}

void MotorDriver::pivotRight(uint8_t speed) {
    _motorA.forward(speed);
    _motorB.stop();
}

void MotorDriver::stopAll() {
    _motorA.stop();
    _motorB.stop();
}

void MotorDriver::brakeAll() {
    _motorA.brake();
    _motorB.brake();
}

void MotorDriver::setMotorA(uint8_t speed, bool forward) {
    if (forward) {
        _motorA.forward(speed);
    } else {
        _motorA.reverse(speed);
    }
}

void MotorDriver::setMotorB(uint8_t speed, bool forward) {
    if (forward) {
        _motorB.forward(speed);
    } else {
        _motorB.reverse(speed);
    }
}

void MotorDriver::drive(float x, float y, uint8_t baseSpeed) {
    float leftSpeed = y + x;
    float rightSpeed = y - x;

    float maxVal = max(abs(leftSpeed), abs(rightSpeed));
    if (maxVal > JOYSTICK_MAX) {
        leftSpeed = (leftSpeed / maxVal) * JOYSTICK_MAX;
        rightSpeed = (rightSpeed / maxVal) * JOYSTICK_MAX;
    }

    uint8_t leftPWM = map(abs((int)leftSpeed), 0, JOYSTICK_MAX, 0, baseSpeed);
    uint8_t rightPWM = map(abs((int)rightSpeed), 0, JOYSTICK_MAX, 0, baseSpeed);

    setMotorA(leftPWM, leftSpeed > 0);
    setMotorB(rightPWM, rightSpeed > 0);
}

void MotorDriver::tankDrive(float leftSpeed, float rightSpeed) {
    uint8_t leftPWM = map(abs((int)leftSpeed), 0, JOYSTICK_MAX, 0, SPEED_MAX);
    uint8_t rightPWM = map(abs((int)rightSpeed), 0, JOYSTICK_MAX, 0, SPEED_MAX);

    setMotorA(leftPWM, leftSpeed > 0);
    setMotorB(rightPWM, rightSpeed > 0);
}

Motor& MotorDriver::getMotorA() { return _motorA; }
Motor& MotorDriver::getMotorB() { return _motorB; }

uint8_t MotorDriver::clampSpeed(int value) {
    if (value < 0) return 0;
    if (value > SPEED_MAX) return SPEED_MAX;
    return (uint8_t)value;
}
