# IoT Multipurpose Agriculture Robot
A Blynk-controlled robot for field monitoring and basic farm tasks.

## Features
- Forward, backward, left and right control from the Blynk app
- Temperature, humidity and soil moisture readings in Blynk
- Gas and rain detection
- Seed sowing mode using a servo motor
- Water pump control through a relay, switched off when rain is detected at the time of the command
- LCD display for pump status and sensor readings

## Hardware
NodeMCU ESP8266, Arduino, DHT11, soil moisture sensor, rain sensor, gas sensor, motor driver, DC motors, servo motor, relay, water pump, 16x2 LCD

## How It Works
The NodeMCU handles Wi-Fi, motors and sensors. It sends text messages over serial to the Arduino, which drives the LCD and pump relay.

## Setup
1. In nodemcu_robot, copy secrets_example.h to secrets.h and fill in your details.
2. Upload nodemcu_robot.ino to the NodeMCU.
3. Upload arduino_lcd_pump.ino to the Arduino.

## Author
Designed and developed independently by Kavya Shree NJ.
