# Smart-Bin
<p align="center"><img src="end-product.png" width="400"></p>

## Overview
Designed and built a smart waste collection bin that monitors its own environment, alerts users when it needs attention, and sends real-time data to the cloud for tracking.
- Duration: Feb 2022
- Role: IoT Engineer
- Software: Arduino IDE, C++, ThingSpeak, Blynk
- Hardware: ESP32 microcontroller, HC-SR04, DHT11, micro servo motor, piezo buzzer, resistors (220Ω), LEDs, and RGB LED

## Project Scope
To build a smart waste collection system that is able to send out notifications, display its data on the actuators, i.e. the Light-Emitting Diodes (LEDs), the Red, Green, Blue LED (RGB LED) and more, additionally send its information to a cloud-based analytics platform.

## Project Features
<ins>**DHT11 (Temperature)**</ins>
- If DHT11 has sensed temperature >35ºC, 
  - Blynk’s LED turns red
  - Phone notification: Hey, your bin has a high temperature!
  - Email notification
    - Subject: Temperature of Smart Bin
    - Message: Hey, please check on your smart bin...A high temperature has been detected! Be careful.
  - Blue LED turns on
  - Serial monitor: Temperature is high: *value*
  - Siren sound emitting from the piezo buzzer
- Else,
  - Blynk’s LED turns green
  - Serial monitor: Temperature is low: *value*
  - Blue LED turns off
  - No sound from piezo buzzer
- The DHT11 sensor will always display the temperature’s value on the Blynk’s Gauge with the maximum temperature of 50ºC.
<br>
<ins>**DHT11 (Humidity)**</ins>
- If DHT11 has sensed humidity > 85%, 
  - Blynk’s LED turns orange
  - Phone notification: Hello, your bin contains wet items!
  - Green LED turn on
  - Serial monitor: Humidity is high: *value*
- Else,
  - Blynk’s LED turns blue
  - Email notification
    - Subject: Humidity of Smart Bin
    - Message: Hi, your bin has a low humidity. It isn't stinky! Great:)
  - Green LED turns off
  - Serial monitor: Humidity is low: *value*
<br>
<ins>**Ultrasonic Sensor A (HC-SR04A)**</ins>
- If HC-SR04A has sensed distance <15cm,
  - Serial monitor: Servo Motor is moving
  - Yellow LED turns on
  - Micro servo motor will move in 180º from its original position
- Else,
  - Serial monitor: Servo Motor is not moving
  - Yellow LED turns off
  - Micro servo motor will not move
<br>
<ins>**Ultrasonic Sensor B (HC-SR04B)**</ins>
- If HC-SR04B has sensed distance <3cm,
  - Blynk’s LCD display: Status: Full + Clear the trash!
  - Phone notification: Hello, please remember to empty your bin! :D
  - Email notification
    - Subject: Status of Smart Bin
    - Message: Hello, your bin is full! Please empty it :D
  - Serial monitor: Status of bin: Full
  - Red LED turns on
- If HC-SR04B has sensed distance >10cm,
  - Blynk’s LCD display: Status: Empty + It’s clean!
  - Serial monitor: Status of bin: Empty
  - Red LED turns off
- If HC-SR04B has sensed distance < 3cm and >10cm,
  - Blynk’s LCD display: Status: Half-full + Reaching limit
  - Phone notification: Hey, your bin is reaching its limit :/
  - Email notification
    - Subject: Status of Smart Bin
    - Message: Hey, your bin is going to be full soon :/
    - Serial monitor: Status of bin: Half-full
  - Red LED turns off
<br>
<ins>**Additional Feature**</ins><br>
Without any condition, the user gets to customize the colour of the RGB LED (or the “nose” of the smart trash bin since it has been placed underneath the HC-SR04A, it looks like a “face”).
