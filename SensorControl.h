#ifndef SENSORCONTROL_H
#define SENSORCONTROL_H

#define CENTER 85
#define LEFT 150
#define RIGHT 30

extern float bestDistance;
extern int bestAngle;
extern int lastBestAngle;

float getDistance();
void fullScan();
float scanRight();
float scanLeft();

#endif