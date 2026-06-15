#ifndef NAVIGATION_H
#define NAVIGATION_H

#include "PinConfig.h"
#include "MotorControl.h"
#include "SensorControl.h"

#define SPEED 100

void avoidObstacle();

void navigate() {
  float frontDist = getDistance();
  Serial.print("Front distance: ");
  Serial.println(frontDist);

  if(frontDist > OBSTACLE_THRESHOLD){ //greater than threshold
    moveForward(SPEED); //full speed
    Serial.println("Moving forward...");
  }
  else{ 
    //Obstacle detected, avoid it
    stopMotors();
    Serial.println("Obstacle detected! ");
    avoidObstacle();
  }
  delay(100);
}

void avoidObstacle(){
  stopMotors();

  fullScan();

  // if(bestDistance < 15){ //dead end reached. Backtrack to previous position
  //   Serial.println("DEAD END! ");
    
  //   backtrack();
  //   return;
  // }

  turnToBestAngle();
  delay(1000);
}

// void avoidObstacle() {
//   //Stop the robot
//   stopMotors();
//   delay(300);

//   //Scan left + right
//   float leftDist = scanLeft();
//   Serial.print("Left: ");
//   Serial.println(leftDist);

//   float rightDist = scanRight();
//   Serial.print("Right: ");
//   Serial.println(rightDist);

//   //Turn towards clearer direction
//   if(leftDist > rightDist){
//     Serial.println("Turning left...");
//     turnLeft(TURN_SPEED, TURN_DURATION);
//   }
//   else{
//     Serial.println("Turning right...");
//     turnRight(TURN_SPEED, TURN_DURATION);
//   }

//   delay(300);
//   stopMotors();
// }

#endif