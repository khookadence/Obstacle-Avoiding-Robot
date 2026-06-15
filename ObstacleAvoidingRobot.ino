#include <Servo.h> //this needs to be before the others
#include "PinConfig.h"
#include "MotorControl.h"
#include "SensorControl.h"
#include "Navigation.h"

#define BUTTON 2
#define CENTER 85
#define LEFT 150
#define RIGHT 30

Servo sensorServo;

int mode = 0;
bool lastButtonState = HIGH;
int echoPin = 9;

// Timing variables
unsigned long lastDebounceTime = 0; //last time the output pin was toggled
const int debounceDelay = 30; //debounce time in ms

void checkButton();
void avoidObstacle();
void checkServo();
void testServo();
//void AStarMode();

/*BUTTON MODES:
1. OFF/Standby
2. Obstacle Avoidance
3. A* Pathfinding
*/
//int count = 1;

void setup() {
  Serial.begin(9600);

  //Button
  pinMode(BUTTON, INPUT_PULLUP);

  //Motor pins
  pinMode(STBY, OUTPUT);
  pinMode(RIGHT_PWM, OUTPUT);
  pinMode(RIGHT_DIR, OUTPUT);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(LEFT_DIR, OUTPUT);

  digitalWrite(STBY, LOW); //motors OFF, enabling time to upload
  delay(5000);

  digitalWrite(STBY, HIGH); //enabling motors
  
  //Ultrasonic
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  sensorServo.attach(ULTRA_SERVO);

  //Line
  pinMode(TRACK_LEFT, INPUT);
  pinMode(TRACK_MIDDLE, INPUT);
  pinMode(TRACK_RIGHT, INPUT);

  // ... other pin setup
  Serial.println("Loop running....");

  //FOR TESTING SERVO:
  //Serial.println("Type: L (left) \nR (right) \nC (centre)");
}

void loop() {
  delay(100);

  checkButton();
  //checkServo();
  //testServo();

  if(mode == 0){ // OFF/standby
    stopMotors();
  }
  else if(mode == 1){ //Obstacle avoidance
    // float forward = getDistance();
    // Serial.print("Distance: ");
    // Serial.println(forward);
    //fullScan();

    //turnToBestAngle();
    //navigate();
    //turnLeft(200, 650);
    turnRight(200, 400);
    stopMotors();
    delay(1000);
  }
  else if(mode == 2){ //A* pathfinding
    //AStarMode();
    stopMotors();
  }
  else{
    stopMotors();
  }

  delay(200);

}

void checkButton(){
  static bool stableState = HIGH;
  bool currentState = digitalRead(BUTTON);
  Serial.println(digitalRead(BUTTON));

  //if button changed
  if(currentState != lastButtonState){
    lastDebounceTime = millis();
  }

  //if stable for some time
  if((millis() - lastDebounceTime) > debounceDelay){
    //if stable state changed
    if(currentState != stableState){
      stableState = currentState;
      //detect press
      if(stableState == LOW){ //LOW = pressed
        mode ++;
        
        if(mode > 2)
          mode = 0;

        Serial.println("Mode: ");
        Serial.println(mode);
      }
    }
    
  }
  lastButtonState = currentState;

  // //Detecting button press
  // if(lastButtonState == HIGH && currentState == LOW){
  //   mode++;

  //   if(mode > 2)
  //     mode = 0;

  //   Serial.println("Mode: ");
  //   Serial.print(mode);

  //   delay(300);
  // }

  // lastButtonState = currentState;
}

void checkServo(){
  //LEFT
  for(int angle = CENTER; angle <= LEFT; angle++){
    sensorServo.write(angle);
    delay(10);
  }
  Serial.println("Looking left...");
  delay(1000);

  //CENTRE
  for(int angle = LEFT; angle >= CENTER; angle--){
    sensorServo.write(angle);
    delay(10);
  }
  Serial.println("Looking forward...");
  delay(1000);

  //RIGHT
  for(int angle = CENTER; angle >= RIGHT; angle--){
    sensorServo.write(angle);
    delay(10);
  }
  Serial.println("Looking right...");
  delay(1000);

  //CENTRE
  for(int angle = RIGHT; angle <= CENTER; angle++){
    sensorServo.write(angle);
    delay(10);
  }
  Serial.println("Looking forward...");
  delay(1000);
}

void testServo(){
  if(Serial.available()){
    char cmd = Serial.read(); //so we can type commands in the serial monitor

    if(cmd == 'L' || cmd == 'l'){
      sensorServo.write(150);
      Serial.println("Left");
    }
    else if(cmd == 'R' || cmd == 'r'){
      sensorServo.write(20);
      Serial.println("Right");
    }
    else if(cmd == 'C' || cmd == 'c'){
      sensorServo.write(85);
      Serial.println("Centre");
    }
  }
}