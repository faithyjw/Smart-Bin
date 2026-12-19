# Smart-Bin

## Overview
<p align="center">
  <img src="end-product.png" width="400">
</p>

Designed and built a smart waste collection bin that monitors its own environment, alerts users when it needs attention, and sends real-time data to the cloud for tracking.
- Duration: Feb 2022
- Role: IoT Engineer
- Software: Arduino IDE, C++, ThingSpeak, Blynk
- Hardware: ESP32 microcontroller, HC-SR04, DHT11, micro servo motor, piezo buzzer, resistors (220Ω), LEDs, and RGB LED

## Project Scope
To build a smart waste collection system that is able to send out notifications, display its data on the actuators, i.e. the Light-Emitting Diodes (LEDs), the Red, Green, Blue LED (RGB LED) and more, additionally send its information to a cloud-based analytics platform.

## Project Features

DHT11 (Temperature)
- If DHT11 has sensed temperature >35ºC, 
  - Blynk’s LED turns red
  - Phone notification: Hey, your bin has a high temperature!
  - Email notification
    - Subject: Temperature of Smart Bin
    - Message: Hey, please check on your smart bin...A high temperature has been detected! Be careful.
  - Blue LED turns on
  - Serial monitor: Temperature is high: [value]
  - Siren sound emitting from the piezo buzzer
