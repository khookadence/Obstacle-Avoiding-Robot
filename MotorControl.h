#ifndef MOTORCONTROL_H
#define MOTORCONTROL_H

#include "PinConfig.h"
#include "SensorControl.h"

/*
turnLeft(200, 900); //Exactly 90 DEGREES
turnRight(200, 150); // ~ 11 DEGREES
*/

void moveForward(int speed) {
  digitalWrite(RIGHT_DIR, HIGH);
  digitalWrite(LEFT_DIR, HIGH);

  analogWrite(LEFT_PWM, speed);
  analogWrite(RIGHT_PWM, speed);
}

void moveBackward(int speed) { 
  digitalWrite(RIGHT_DIR, LOW);
  digitalWrite(LEFT_DIR, LOW);

  analogWrite(LEFT_PWM, speed);
  analogWrite(RIGHT_PWM, speed);
}

void turnLeft(int speed, int duration) {
  //Left back, right forward
  digitalWrite(RIGHT_DIR, HIGH); //forward
  digitalWrite(LEFT_DIR, LOW); //back

  analogWrite(RIGHT_PWM, speed);
  analogWrite(LEFT_PWM, speed);

  delay(duration);
}

void turnRight(int speed, int duration){
  //Left back, right forward
  digitalWrite(RIGHT_DIR, LOW); //forward
  digitalWrite(LEFT_DIR, HIGH); //back

  analogWrite(RIGHT_PWM, speed);
  analogWrite(LEFT_PWM, speed);

  delay(duration);
}

void stopMotors() {
  analogWrite(RIGHT_PWM, 0);
  analogWrite(LEFT_PWM, 0);
}

void turnToBestAngle(){
  int referenceAngle = bestAngle - 90;

  Serial.print("Best Angle: ");
  Serial.println(bestAngle);

  Serial.print("Reference Angle: ");
  Serial.println(referenceAngle);
  delay(2000);

  if(abs(referenceAngle) < 10){ //it's within 76-105 degrees which is basically forward
    Serial.println("Already kinda facing target");
    return;
  }

  int turnTime = abs(referenceAngle) * 10;
  turnTime = constrain(turnTime, 100, 800);

  
  Serial.print("Turn time: ");
  Serial.println(turnTime);
  delay(500);

  if(referenceAngle > 0){ //turn left 
    turnLeft(200, turnTime);
  }
  else if(referenceAngle < 0){ //right b/c angle is < 0
    turnRight(200, turnTime);
  }

  // void backtrack(){
  //   Serial.println("Back tracking! ");

  // }

  stopMotors();
}

#endif