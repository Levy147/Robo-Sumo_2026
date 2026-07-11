#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE

#include <Dabble.h>
#include "Config.h"
#include "MotorDriver.h"

MotorDriver driver;

// Estado del modo de control
enum ControlMode {
    MODE_JOYSTICK,
    MODE_BUTTONS,
    MODE_TANK
};

ControlMode currentMode = MODE_JOYSTICK;
bool turboActive = false;

// ============================================================
// SETUP
// ============================================================
void setup() {
    Serial.begin(DEBUG_BAUD);
    Dabble.begin(BT_BAUD);

    driver.begin();

    Serial.println(F("========================================"));
    Serial.println(F("  ROBO-SUMO - MODO PRUEBAS"));
    Serial.println(F("  Arduino Mega + L298N + Dabble"));
    Serial.println(F("========================================"));
    Serial.println(F("Conecta tu telefono por Bluetooth..."));
    Serial.println(F("Modos: Joystick | Botones | Tank Drive"));
    Serial.println();
}

// ============================================================
// LOOP
// ============================================================
void loop() {
    Dabble.processInput();

    handleModeSwitch();
    handleTurbo();
    handleEmergencyStop();

    switch (currentMode) {
        case MODE_JOYSTICK:
            controlJoystick();
            break;
        case MODE_BUTTONS:
            controlButtons();
            break;
        case MODE_TANK:
            controlTankDrive();
            break;
    }

    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 500) {
        printStatus();
        lastPrint = millis();
    }
}

// ============================================================
// MODO JOYSTICK - Control proporcional con eje X/Y
// ============================================================
void controlJoystick() {
    float x = GamePad.getXaxisData();
    float y = GamePad.getYaxisData();

    // Zona muerta
    if (abs(x) <= JOYSTICK_DEADZONE && abs(y) <= JOYSTICK_DEADZONE) {
        driver.stopAll();
        return;
    }

    uint8_t speed = turboActive ? SPEED_TURBO : SPEED_NORMAL;
    driver.drive(x, y, speed);
}

// ============================================================
// MODO BOTONES - Direccionales discretos
// ============================================================
void controlButtons() {
    uint8_t speed = turboActive ? SPEED_TURBO : SPEED_NORMAL;

    if (GamePad.isUpPressed()) {
        driver.moveForward(speed);
    } else if (GamePad.isDownPressed()) {
        driver.moveBackward(speed);
    } else if (GamePad.isLeftPressed()) {
        driver.turnLeft(speed);
    } else if (GamePad.isRightPressed()) {
        driver.turnRight(speed);
    } else {
        driver.stopAll();
    }
}

// ============================================================
// MODO TANK DRIVE - Joystick izquierdo = Motor A, derecho = Motor B
// ============================================================
void controlTankDrive() {
    float x = GamePad.getXaxisData();
    float y = GamePad.getYaxisData();

    // Usar eje Y para ambos motores, X para diferencial
    float leftSpeed = y + x;
    float rightSpeed = y - x;

    if (abs(leftSpeed) <= JOYSTICK_DEADZONE && abs(rightSpeed) <= JOYSTICK_DEADZONE) {
        driver.stopAll();
        return;
    }

    uint8_t maxSpeed = turboActive ? SPEED_TURBO : SPEED_NORMAL;

    // Normalizar
    float maxVal = max(abs(leftSpeed), abs(rightSpeed));
    if (maxVal > JOYSTICK_MAX) {
        leftSpeed = (leftSpeed / maxVal) * JOYSTICK_MAX;
        rightSpeed = (rightSpeed / maxVal) * JOYSTICK_MAX;
    }

    uint8_t leftPWM = map(abs((int)leftSpeed), 0, (int)JOYSTICK_MAX, 0, maxSpeed);
    uint8_t rightPWM = map(abs((int)rightSpeed), 0, (int)JOYSTICK_MAX, 0, maxSpeed);

    driver.setMotorA(leftPWM, leftSpeed > 0);
    driver.setMotorB(rightPWM, rightSpeed > 0);
}

// ============================================================
// CAMBIO DE MODO - Triangulo cicla entre modos
// ============================================================
void handleModeSwitch() {
    static bool lastTriangle = false;
    bool currentTriangle = GamePad.isTrianglePressed();

    if (currentTriangle && !lastTriangle) {
        currentMode = (ControlMode)((currentMode + 1) % 3);
        driver.stopAll();

        const char* modeNames[] = {"JOYSTICK", "BOTONES", "TANK DRIVE"};
        Serial.print(F("Modo: "));
        Serial.println(modeNames[currentMode]);
    }
    lastTriangle = currentTriangle;
}

// ============================================================
// TURBO - Cuadrado activa/desactiva turbo
// ============================================================
void handleTurbo() {
    static bool lastSquare = false;
    bool currentSquare = GamePad.isSquarePressed();

    if (currentSquare && !lastSquare) {
        turboActive = !turboActive;
        Serial.print(F("Turbo: "));
        Serial.println(turboActive ? F("ON") : F("OFF"));
    }
    lastSquare = currentSquare;
}

// ============================================================
// PARADA DE EMERGENCIA - Cruz frena todo
// ============================================================
void handleEmergencyStop() {
    if (GamePad.isCrossPressed()) {
        driver.brakeAll();
    }
}

// ============================================================
// STATUS DEBUG
// ============================================================
void printStatus() {
    if (!Serial) return;

    Motor& mA = driver.getMotorA();
    Motor& mB = driver.getMotorB();

    Serial.print(F("A:"));
    Serial.print(mA.isMoving() ? (mA.getSpeed() > 0 ? "FWD" : "REV") : "STOP");
    Serial.print(F("("));
    Serial.print(mA.getSpeed());
    Serial.print(F(") B:"));
    Serial.print(mB.isMoving() ? (mB.getSpeed() > 0 ? "FWD" : "REV") : "STOP");
    Serial.print(F("("));
    Serial.print(mB.getSpeed());
    Serial.print(F(") Mode:"));

    const char* modeNames[] = {"JOY", "BTN", "TANK"};
    Serial.print(modeNames[currentMode]);
    Serial.print(F(" T:"));
    Serial.println(turboActive ? F("ON") : F("OFF"));
}
