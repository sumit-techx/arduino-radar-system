# Arduino-Based Distance Detection and Multi-Level Alert System

## Overview
This project is an Arduino-based embedded system that detects the distance of an object using an ultrasonic sensor and provides real-time multi-level feedback using LEDs, a buzzer, and a servo-based scanning mechanism. The system also displays real-time data on a laptop.

## Working Principle
The system measures the distance of an object using an ultrasonic sensor. Based on predefined distance thresholds, it activates different outputs:

- **Far Distance:** All 3 green LEDs ON, no buzzer sound  
- **Moderate Distance:** 2 green LEDs ON, 1 red LED ON, slow buzzer beep  
- **Close Distance:** 1 green LED ON, 2 red LEDs ON, fast buzzer beep  
- **Very Close Distance:** All 3 red LEDs ON, continuous buzzer sound  

Additionally, a servo motor is used for angular positioning, and real-time data is visualized on a laptop screen.

## Features
- Real-time distance measurement using ultrasonic sensor  
- Multi-level LED warning system (green and red indicators)  
- Distance-based buzzer alerts (varying intensity)  
- Servo motor for angular positioning  
- Real-time data display on laptop (serial communication)

## Components Used
- Arduino Uno  
- HC-SR04 Ultrasonic Sensor  
- SG90 Servo Motor  
- LEDs (3 Green, 3 Red)  
- Buzzer  
- Breadboard and connecting wires  

## Limitations
- The ultrasonic sensor is not physically mounted on the servo motor, so full 360-degree scanning is not implemented.

## Future Improvements
- Mount sensor on servo for full radar-style scanning  
- Develop graphical radar interface  
- Improve accuracy using signal filtering techniques  
- Add wireless communication module  

## Author
Sumit Kumar
Electronics and Control Engineering Graduate