#include "minikame.h"
#include <Adafruit_PWMServoDriver.h>
#include <Arduino.h>

// Initialize the PCA9685 driver instance internally
static Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// Servo calibration constants for PCA9685 (12-bit resolution: 0 - 4095)
#define SERVOMIN  150 // Minimum pulse length count
#define SERVOMAX  600 // Maximum pulse length count

void MiniKame::init() {
    // Map between servos and PCA9685 channel indexes (0 to 7)
    board_pins[0] = 0;
    board_pins[1] = 1;
    board_pins[2] = 2;
    board_pins[3] = 3;
    board_pins[4] = 4;
    board_pins[5] = 5;
    board_pins[6] = 6;
    board_pins[7] = 7;

    // Trim values for zero position calibration
    trim[0] = 0;
    trim[1] = -8;
    trim[2] = 8;
    trim[3] = -4;
    trim[4] = -12;
    trim[5] = 1;
    trim[6] = -4;
    trim[7] = 2;

    // Start the PCA9685 board and set frequency to 50Hz for standard servos
    pwm.begin();
    pwm.setOscillatorFrequency(27000000);
    pwm.setPWMFreq(50);  
}

// Replaced old servo.write with PCA9685 mapping
void MiniKame::setServo(int id, float degrees) {
    float angle = degrees + trim[id];
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;

    int pulse = map(angle, 0, 180, SERVOMIN, SERVOMAX);
    pwm.setPWM(board_pins[id], 0, pulse);
}

void MiniKame::home() {
    // Smoothly transition from whatever position the servos are in to perfect 90°
    for (int step = 0; step <= 5; step++) {
        for (int i = 0; i < 8; i++) {
            setServo(i, 90); 
        }
        delay(15); 
    }

    // FINAL LOCK: Explicitly force every single servo pin to exactly 90 degrees
    for (int i = 0; i < 8; i++) {
        setServo(i, 90);
    }
}

void MiniKame::walk(float steps, int T) {
    int total_steps = abs(steps);

    for (int s = 0; s < total_steps; s++) {
        for (int i = 0; i < 100; i += 10) {
            float a = i * 2.0 * PI / 100.0; 
            
            // 1. WALK BACKWARD
            if (steps < 0) {
                // Diagonal Pair 1
                setServo(0, 90 - 20 * sin(a)); 
                setServo(1, 90 + 25 * cos(a)); 
                setServo(6, 90 + 20 * sin(a)); 
                setServo(7, 90 - 25 * cos(a)); 

                // Diagonal Pair 2
                setServo(2, 90 + 20 * sin(a)); 
                setServo(3, 90 - 25 * cos(a)); 
                setServo(4, 90 - 20 * sin(a)); 
                setServo(5, 90 + 25 * cos(a)); 
            } 
            // 2. WALK FORWARD
            else {
                // Diagonal Pair 1
                setServo(0, 90 + 20 * sin(a));
                setServo(1, 90 + 25 * cos(a));
                setServo(6, 90 - 20 * sin(a));
                setServo(7, 90 - 25 * cos(a));

                // Diagonal Pair 2
                setServo(2, 90 - 20 * sin(a));
                setServo(3, 90 - 25 * cos(a));
                setServo(4, 90 + 20 * sin(a));
                setServo(5, 90 + 25 * cos(a));
            }
            
            delay(T / 10);
        }
    }
}
void MiniKame::turnL(float steps, int T) {
    for (int s = 0; s < steps; s++) {
        for (int i = 0; i < 100; i += 10) {
            float a = i * 2.0 * PI / 100.0;
            
            // Diagonal Pair 1: Front Right and Rear Left swing to twist left
            setServo(0, 90 + 20 * sin(a)); 
            setServo(1, 90 + 25 * cos(a)); 
            setServo(6, 90 - 20 * sin(a)); 
            setServo(7, 90 - 25 * cos(a)); 

            // Diagonal Pair 2: Rear Right and Front Left swing to twist left
            setServo(2, 90 + 20 * sin(a)); 
            setServo(3, 90 - 25 * cos(a)); 
            setServo(4, 90 - 20 * sin(a)); 
            setServo(5, 90 + 25 * cos(a)); 
            
            delay(T / 10);
        }
    }
    home();
}

// FIXED: Smooth continuous Right Turning using perfect forward diagonal gait pairings
void MiniKame::turnR(float steps, int T) {
    for (int s = 0; s < steps; s++) {
        for (int i = 0; i < 100; i += 10) {
            float a = i * 2.0 * PI / 100.0;
            
            // Diagonal Pair 1: Front Right and Rear Left swing to twist right
            setServo(0, 90 - 20 * sin(a)); 
            setServo(1, 90 + 25 * cos(a)); 
            setServo(6, 90 + 20 * sin(a)); 
            setServo(7, 90 - 25 * cos(a)); 

            // Diagonal Pair 2: Rear Right and Front Left swing to twist right
            setServo(2, 90 - 20 * sin(a)); 
            setServo(3, 90 - 25 * cos(a)); 
            setServo(4, 90 + 20 * sin(a)); 
            setServo(5, 90 + 25 * cos(a)); 
            
            delay(T / 10);
        }
    }
    home();
}

void MiniKame::turnL_About(int T) {
    for (int s = 0; s < 4; s++) { 
        for (int i = 0; i < 100; i += 10) {
            float a = i * 2.0 * PI / 100.0;
            
            setServo(0, 90 + 20 * sin(a));  
            setServo(2, 90 - 20 * sin(a));  
            setServo(4, 90 - 20 * sin(a));  
            setServo(6, 90 + 20 * sin(a));  
            
            setServo(1, 90 + 25 * cos(a));
            setServo(3, 90 - 25 * cos(a));
            setServo(5, 90 + 25 * cos(a));
            setServo(7, 90 - 25 * cos(a));
            
            delay(T / 10);
        }
    }
    home(); 
}

void MiniKame::turnR_About(int T) {
    for (int s = 0; s < 4; s++) { 
        for (int i = 0; i < 100; i += 10) {
            float a = i * 2.0 * PI / 100.0;
            
            setServo(0, 90 - 20 * sin(a));  
            setServo(2, 90 + 20 * sin(a));  
            setServo(4, 90 + 20 * sin(a));  
            setServo(6, 90 - 20 * sin(a));  
            
            setServo(1, 90 + 25 * cos(a));
            setServo(3, 90 - 25 * cos(a));
            setServo(5, 90 + 25 * cos(a));
            setServo(7, 90 - 25 * cos(a));
            
            delay(T / 10);
        }
    }
    home(); 
}

void MiniKame::jump() {
    // 1. QUICK CROUCH
    setServo(1, 40);  
    setServo(3, 40);  
    setServo(5, 140); 
    setServo(7, 140); 
    delay(300);       

    // 2. EXPLOSIVE LAUNCH
    setServo(1, 140); 
    setServo(3, 140); 
    setServo(5, 40);  
    setServo(7, 40);  
    delay(250);       

    // 3. RECOVER
    home();
}

void MiniKame::dance(float steps, int T) {
    for (int s = 0; s < steps; s++) {
        setServo(1, 60);  setServo(7, 60); delay(T / 4);
        setServo(3, 60);  setServo(5, 60); delay(T / 4);
        setServo(1, 120); setServo(7, 120); delay(T / 4);
        setServo(3, 120); setServo(5, 120); delay(T / 4);
    }
    home();
}