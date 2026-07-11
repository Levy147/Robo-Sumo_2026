#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// CONFIGURACION DE PINES - ESP32 + L298N
// ============================================================

// Motor A (Izquierdo)
#define MOTOR_A_ENA  25  // PWM - Velocidad
#define MOTOR_A_IN1  26  // Direccion
#define MOTOR_A_IN2  27  // Direccion

// Motor B (Derecho)
#define MOTOR_B_ENB  14  // PWM - Velocidad
#define MOTOR_B_IN3  12  // Direccion
#define MOTOR_B_IN4  13  // Direccion

// Bluetooth Serial (Serial2 en ESP32)
#define BT_RX_PIN    16  // GPIO16 - RX2
#define BT_TX_PIN    17  // GPIO17 - TX2
#define BT_BAUD      9600

// ============================================================
// PARAMETROS DE CONTROL
// ============================================================
#define SPEED_MAX        255
#define SPEED_TURBO      255
#define SPEED_NORMAL     180
#define SPEED_SLOW       120
#define SPEED_TURN       150

// Joystick: rango de Dabble es -7 a 7
#define JOYSTICK_DEADZONE  1
#define JOYSTICK_MAX       7.0

// Debug serial (USB)
#define DEBUG_BAUD   115200

#endif
