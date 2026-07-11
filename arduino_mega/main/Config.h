#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// CONFIGURACION DE PINES - ARDUINO MEGA + L298N
// ============================================================

// Motor A (Izquierdo)
#define MOTOR_A_ENA  2   // PWM - Velocidad
#define MOTOR_A_IN1  4   // Direccion
#define MOTOR_A_IN2  5   // Direccion

// Motor B (Derecho)
#define MOTOR_B_ENB  3   // PWM - Velocidad
#define MOTOR_B_IN3  7   // Direccion
#define MOTOR_B_IN4  8   // Direccion

// Bluetooth (HM-10/HC-05) - Serial1
#define BT_RX_PIN    19  // RX1
#define BT_TX_PIN    18  // TX1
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

// Debug serial
#define DEBUG_BAUD   115200

#endif
