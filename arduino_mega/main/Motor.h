#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor {
public:
    Motor(uint8_t pinEn, uint8_t pinIn1, uint8_t pinIn2, const char* name);

    void begin();
    void forward(uint8_t speed);
    void reverse(uint8_t speed);
    void stop();
    void brake();

    uint8_t getSpeed() const;
    bool isMoving() const;
    const char* getName() const;

private:
    uint8_t _pinEn;
    uint8_t _pinIn1;
    uint8_t _pinIn2;
    uint8_t _speed;
    bool _moving;
    const char* _name;

    void setDirection(bool fwd);
};

#endif
