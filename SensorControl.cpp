#include <Arduino.h>
#include "SensorControl.h"
#include <Servo.h>
#include "PinConfig.h"

extern Servo sensorServo; //including object from .ino file

float bestDistance = 0;
int bestAngle = 90;
int lastBestAngle = 90;

//ULTRASONIC
/*
  2 pins for calculating distance:
  1. Trig --> 'speaker' that sends out initial sound wave 
  2. Echo --> 'ear' that listems for the returning wave
*/

float getDistance(){
  long duration;
  float distance;

  //1. Send the pulse
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10); //Trig pin high for 10 microseconds
  digitalWrite(TRIG, LOW);

  // 2. Measure the time it takes to return
  duration = pulseIn(ECHO, HIGH, 30000); //30000 = 30ms timeout

  if(duration == 0){
    Serial.println("No echo!");
    return -1;
  }

  //3. Calculate distance in cm
  distance = duration * 0.034 / 2; //cm

  delay(10);

  return distance; //cm
}

void fullScan(){
  bestDistance = 0;
  bestAngle = 90;

  for(int angle = 160; angle >= 20; angle -= 5){
    sensorServo.write(angle);
    delay(500); //allow servo to reach position

    float d = getDistance();

    if(d <= 0 || d > 400) continue; //skip invalid readings

    Serial.print("Angle:");
    Serial.println(angle);
    Serial.print("Dist: ");
    Serial.println(d);

    if(d > bestDistance){
      bestDistance = d;
      bestAngle = angle;
      lastBestAngle = angle;
    }
  }

  Serial.print("Fatherst distance: ");
  Serial.println(bestDistance);
  Serial.print("at angle:");
  Serial.println(bestAngle);

  sensorServo.write(90);
  
}

float scanLeft(){
  //Left
  for(int angle = CENTER; angle <= LEFT; angle++){ //look left
    sensorServo.write(angle);
    delay(10);
  } 
  delay(500);
  float leftDist = getDistance();
  Serial.print("Left distance: ");
  Serial.println(leftDist);

  return leftDist;
}

float scanRight(){
  //Right
  for(int angle = LEFT; angle >= RIGHT; angle--){ //look right
    sensorServo.write(angle);
    delay(10);
  }
  delay(500);
  float rightDist = getDistance();
  Serial.print("Right distance: ");
  Serial.println(rightDist);


  sensorServo.write(90); //center servo back
  delay(500);

  return rightDist;
}

//LINE TRACKING