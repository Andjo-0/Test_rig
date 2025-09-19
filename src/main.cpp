#include <Arduino.h>
#include <Wire.h>
#include "AS5600.h"

AS5600 ASL;  // Create sensor object

// Pin definitions
const int Single_channel_pin = 21;  // STBY / Single-channel enable
const int InA_pin            = 33;  // INA1
const int InB_pin            = 25;  // INA2
const int PWM_pin            = 32;  // PWMA

const int SCL_pin            = 23;  // I2C SCL
const int SDA_pin            = 22;  // I2C SDA

const int Fault_pin1         = 26;  // LO1
const int Fault_pin2         = 27;  // LO2

// PWM configuration

const int pwmDuty    = 225;    // ~78% duty

void setup() {
    Serial.begin(115200);
    delay(100);

    // I2C setup
    Wire.begin(SDA_pin, SCL_pin);

    // Initialize AS5600
    ASL.begin(-1); // No direction pin
    ASL.setDirection(AS5600_CLOCK_WISE);

    // Configure motor driver pins
    pinMode(PWM_pin, OUTPUT);
    pinMode(Single_channel_pin, OUTPUT);
    pinMode(InA_pin, OUTPUT);
    pinMode(InB_pin, OUTPUT);

    pinMode(Fault_pin1, INPUT_PULLUP);
    pinMode(Fault_pin2, INPUT_PULLUP);

    // Enable single-channel mode / STBY
    digitalWrite(Single_channel_pin, HIGH);

    analogWrite(PWM_pin,pwmDuty);

    // Check sensor connection
    if (!ASL.isConnected()) {
        Serial.println("AS5600 not found! Check wiring.");
        while (1); // halt
    }

    Serial.println("AS5600 ready!");
    Serial.print("I2C Address: 0x");
    Serial.println(ASL.getAddress(), HEX);


}

void loop() {
    // Forward direction
    digitalWrite(InA_pin, HIGH);
    digitalWrite(InB_pin, LOW);

    // Read AS5600 angle
    float angle_deg = ASL.readAngle();
    float raw_deg   = ASL.rawAngle() * AS5600_RAW_TO_DEGREES;

    Serial.print("Angle: ");
    Serial.print(angle_deg);
    Serial.print("\tRaw: ");
    Serial.println(raw_deg);

    // Check motor driver faults
    bool fault1 = (digitalRead(Fault_pin1) == LOW);
    bool fault2 = (digitalRead(Fault_pin2) == LOW);

    if (fault1 || fault2) {
        Serial.print("ERROR: Motor driver reported a fault! ");
        if (fault1) Serial.print("[LO1]");
        if (fault2) Serial.print("[LO2]");
        Serial.println();
    }
}
