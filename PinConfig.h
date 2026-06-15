#ifndef PINCONFIG_H
#define PINCONFIG_H

#define STBY 3
#define modeSwitch 2 //button

// MOTOR PINS (L298N)
// Right Side (M2 + M4)
const int RIGHT_PWM = 5; //speed (PWM)
const int RIGHT_DIR = 7; //direction

// Left Side (M1 + M3)
const int LEFT_PWM = 6; 
const int LEFT_DIR = 8; 

// SENSOR PINS
const int ULTRASONIC_SERVO = 10; //P10
const int TRIG = 13; //P9
const int ECHO = 12; //P8

//UART (CAMERA)
const int CAM_TX = 1; //Transmit
const int CAM_RX = 0; //Recieve

const int ULTRA_SERVO = 10;

//BUTTON
const int BUTTON = 2;

// //GYRO + ACCEL
// const int SDA = A4; //serial data
// const int SCL = A5; //serial clock

//LINE TRACKING (3 SENSORS)
const int TRACK_LEFT = A0;
const int TRACK_MIDDLE = A1;
const int TRACK_RIGHT = A2;

// Tuning parameters
const int OBSTACLE_THRESHOLD = 30; // cm
const int MAX_SPEED = 225;
const int TURN_SPEED = 100;
const int TURN_DURATION = 400;

#endif