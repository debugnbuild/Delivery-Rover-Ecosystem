#include <Servo.h>

// --- SERVO ---
Servo servoLeft;
Servo servoRight;
const int PIN_L = 7;
const int PIN_R = 12; 
int currentAngle = 0;

// --- MOTORS L298N ---
const int IN1 = 2; 
const int IN2 = 3; 
const int IN3 = 4; 
const int IN4 = 8;  
const int ENA = 11; 
const int ENB = 5; 

const int BASE_SPEED = 200;

float STR_L = 0.93; float STR_R = 1.0; 
float TRN_L = 0.87; float TRN_R = 1.0;

enum Motion { FORWARD, BACKWARD, LEFT, RIGHT, STOP };

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  
  drive(STOP);

  servoLeft.write(0);
  servoRight.write(180);
  delay(10);
  attachServos();
  delay(500);
  detachServos(); 
}

void loop() {
  // 1. Lid open
  openLid(90);
  delay(1000);
  closeLid();
  delay(2000); 

  // 2. Move to the target
  drive(FORWARD);  delay(3000); drive(STOP); delay(100);
  drive(RIGHT);    delay(550);  drive(STOP); delay(100);
  drive(FORWARD);  delay(7000); drive(STOP); delay(100);
  drive(LEFT);     delay(1080); drive(STOP); delay(100);

  // 3. Open
  openLid(90);
  delay(1000);
  closeLid();
  delay(100);

  // 2. Move back
  drive(FORWARD);  delay(7000); drive(STOP); delay(100);
  drive(LEFT);     delay(550);  drive(STOP); delay(100);
  drive(FORWARD);  delay(3000); drive(STOP); delay(100);
  drive(LEFT);     delay(1080); drive(STOP); delay(100);
}

// --- Lid functions ---
void openLid(int target) {
  attachServos();
  moveSmooth(target);
  delay(200);
  detachServos();
}

void closeLid() {
  attachServos();
  moveSmooth(0);
  delay(200);
  detachServos();
}

void moveSmooth(int target) {
  int start = currentAngle;
  for (int i = 0; i <= 100; i++) {
    float t = (float)i / 100.0;
    float phase = (1.0 - cos(t * PI)) / 2.0;
    currentAngle = start + (target - start) * phase;
    servoLeft.write(currentAngle);
    servoRight.write(180 - currentAngle);
    delay(20); 
  }
}

void attachServos() {
  servoLeft.attach(PIN_L, 500, 2400);
  servoRight.attach(PIN_R, 500, 2400);
}

void detachServos() {
  servoLeft.detach();
  servoRight.detach();
}

// --- Move functions ---
void drive(Motion type) {
  int dirL = 0, dirR = 0;
  float kL = 1.0, kR = 1.0;

  switch (type) {
    case FORWARD:  dirL = 1;  dirR = 1;  kL = STR_L; kR = STR_R; break;
    case BACKWARD: dirL = -1; dirR = -1; kL = STR_L; kR = STR_R; break;
    case LEFT:     dirL = 1;  dirR = -1; kL = TRN_L; kR = TRN_R; break;
    case RIGHT:    dirL = -1; dirR = 1;  kL = TRN_L; kR = TRN_R; break;
    case STOP:     dirL = 0;  dirR = 0;  break;
  }

  analogWrite(ENA, BASE_SPEED * kL);
  analogWrite(ENB, BASE_SPEED * kR);

  digitalWrite(IN1, dirL > 0);
  digitalWrite(IN2, dirL < 0);
  digitalWrite(IN3, dirR > 0);
  digitalWrite(IN4, dirR < 0);
}
