#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include "Motor.h"

class MotorDriver {
public:
    MotorDriver();

    void begin();

    void moveForward(uint8_t speed);
    void moveBackward(uint8_t speed);
    void turnLeft(uint8_t speed);
    void turnRight(uint8_t speed);
    void pivotLeft(uint8_t speed);
    void pivotRight(uint8_t speed);
    void stopAll();
    void brakeAll();

    void setMotorA(uint8_t speed, bool forward);
    void setMotorB(uint8_t speed, bool forward);

    void drive(float x, float y, uint8_t baseSpeed);
    void tankDrive(float leftSpeed, float rightSpeed);

    Motor& getMotorA();
    Motor& getMotorB();

private:
    Motor _motorA;
    Motor _motorB;

    uint8_t clampSpeed(int value);
};

#endif
