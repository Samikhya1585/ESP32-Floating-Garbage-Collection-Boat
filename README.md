# ESP32-Based Floating Garbage Collection Boat 🚤

A Wi-Fi controlled floating garbage collection boat using ESP32 with ultrasonic obstacle detection.

## 📌 Project Overview

This project aims to develop a floating robotic boat capable of collecting floating waste from water surfaces. The system uses an ESP32 microcontroller for wireless control, an ultrasonic sensor for obstacle detection, and a motor-driven mesh conveyor mechanism for garbage collection.

## ✨ Features

- Wi-Fi-based wireless control.
- Forward, backward, left and right movement.
- Ultrasonic obstacle detection.
- Automatic stopping when an obstacle is detected within 40 cm.
- Motor-driven garbage collection mechanism.
- Relay-controlled cleaning belt.

## 🔧 Hardware Components

- ESP32 Development Board
- HC-SR04 Ultrasonic Sensor
- L298N Motor Driver
- DC Motors
- Relay Module
- Buck Converter
- Battery
- Mesh Conveyor
- Garbage Collection Bucket
- Floating Support Structure

## 💻 Software Used

- Arduino IDE / ESP32 Arduino Core
- Embedded C++
- HTML, CSS and JavaScript
- ESP32 WebServer Library
- Wi-Fi Library



## ⚙️ Working Principle

The ESP32 creates a Wi-Fi access point and hosts a web-based control interface. Users can connect through a mobile phone or laptop and control the boat's movement.

The HC-SR04 ultrasonic sensor measures the distance to nearby obstacles. If an obstacle is detected within the configured threshold, the boat stops.

A motor-driven mesh conveyor collects floating waste and transfers it into the collection bucket.

## 🚀 Future Improvements

- GPS-based navigation.
- Improved autonomous navigation.
- Water quality monitoring.
- Solar-powered operation.
- Improved waste detection.

## 🎥 Project Demonstration

Watch our hardware prototype in action:

[▶ Watch the Floating Garbage Collection Boat Demo](https://youtube.com/shorts/WvyUXBE4eE0?feature=share)