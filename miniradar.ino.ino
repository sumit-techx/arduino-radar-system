#include <Servo.h>

Servo radarServo;

// LED pins
const int green1 = 2;
const int green2 = 3;
const int green3 = 4;

const int red1 = 5;
const int red2 = 6;
const int red3 = 7;

const int buzzer = 8;

// Ultrasonic sensor pins
const int trigPin = 10;
const int echoPin = 11;

long duration;
int distance;
int pos = 0;

// Stage tracking
int lastStage = -1;

// For non-blocking short beeps
unsigned long beepStart = 0;
bool beepOn = false;

void setup() {
  radarServo.attach(9);

  pinMode(green1, OUTPUT);
  pinMode(green2, OUTPUT);
  pinMode(green3, OUTPUT);

  pinMode(red1, OUTPUT);
  pinMode(red2, OUTPUT);
  pinMode(red3, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  return distance;
}

void updateLEDs(int stage) {
  // Turn off all LEDs
  digitalWrite(green1, LOW);
  digitalWrite(green2, LOW);
  digitalWrite(green3, LOW);
  digitalWrite(red1, LOW);
  digitalWrite(red2, LOW);
  digitalWrite(red3, LOW);

  switch(stage) {
    case 0: // far: all green
      digitalWrite(green1, HIGH);
      digitalWrite(green2, HIGH);
      digitalWrite(green3, HIGH);
      break;
    case 1: // stage1
      digitalWrite(green2, HIGH);
      digitalWrite(green3, HIGH);
      digitalWrite(red1, HIGH);
      break;
    case 2: // stage2
      digitalWrite(green3, HIGH);
      digitalWrite(red1, HIGH);
      digitalWrite(red2, HIGH);
      break;
    case 3: // danger
      digitalWrite(red1, HIGH);
      digitalWrite(red2, HIGH);
      digitalWrite(red3, HIGH);
      break;
  }
}

void updateBuzzer(int stage) {
  unsigned long now = millis();

  switch(stage) {
    case 0: // far: no beep
      noTone(buzzer);
      beepOn = false;
      break;
    case 1: // stage1: short beep every 200ms
      if(!beepOn || now - beepStart >= 200){
        tone(buzzer, 1000);
        beepStart = now;
        beepOn = true;
      }
      break;
    case 2: // stage2: short beep faster
      if(!beepOn || now - beepStart >= 100){
        tone(buzzer, 1200);
        beepStart = now;
        beepOn = true;
      }
      break;
    case 3: // danger: continuous beep
      tone(buzzer, 1500);
      beepOn = true;
      break;
  }
}

void setOutputs(int d) {
  int stage;
  if(d > 40) stage = 0;
  else if(d > 25) stage = 1;
  else if(d > 10) stage = 2;
  else stage = 3;

  if(stage != lastStage){
    lastStage = stage;
    updateLEDs(stage); // update LEDs only on stage change
  }
  updateBuzzer(stage); // update buzzer every loop
}

void loop() {
  for(pos = 0; pos <= 180; pos+=2){
    radarServo.write(pos);
    int d = getDistance();
    setOutputs(d);
    Serial.print(pos);
    Serial.print(",");
    Serial.println(d);
    delay(15);
  }

  for(pos = 180; pos >= 0; pos-=2){
    radarServo.write(pos);
    int d = getDistance();
    setOutputs(d);
    Serial.print(pos);
    Serial.print(",");
    Serial.println(d);
    delay(15);
  }
}
