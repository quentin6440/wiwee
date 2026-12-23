
#pragma once

#include <Arduino.h>

// ==========================================
// PINS
// ==========================================

constexpr uint8_t ULTRASONIC_PIN = A3;
constexpr uint8_t SERVO_PIN = 9;

// L293DNE
constexpr uint8_t MOTOR_EN = 6;
constexpr uint8_t MOTOR_IN1 = 7;
constexpr uint8_t MOTOR_IN2 = 8;

// ==========================================
// CONFIGURATION
// ==========================================

constexpr int RADAR_MIN = 20;
constexpr int RADAR_MAX = 160;
constexpr int RADAR_STEP = 2;

constexpr unsigned long DISPLAY_INTERVAL = 500;

// ==========================================
// DATA
// ==========================================

struct SensorData
{
    int distance;
};

// ==========================================
// FUNCTIONS
// ==========================================

void readSensors(SensorData &sensors);

void initHead();
void updateHead();

void initMotor();
void stopMotor();

void updateBehavior(const SensorData &sensors);

void initDisplay();
void updateDisplay(const SensorData &sensors);
