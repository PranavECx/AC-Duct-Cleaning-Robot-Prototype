# 🤖 AC Duct Cleaning Robot – IoT-Based Prototype

**An Embedded Systems and IoT-Based Prototype for Air Conditioning Duct Inspection and Cleaning**

The AC Duct Cleaning Robot is a prototype developed to assist in the inspection and cleaning of air conditioning ducts. It combines wireless robotic movement, sensor-based dust detection, obstacle monitoring and camera-based visual inspection.

The system uses two independent microcontroller platforms: an **ESP8266 NodeMCU** for robot movement and sensor-based control, and an **ESP32-CAM** for live visual monitoring.

---

## 📌 Project Overview

Cleaning air conditioning ducts manually can be difficult, particularly in narrow and less accessible spaces.

This project explores a compact robotic approach to duct cleaning by integrating embedded systems, wireless communication, sensors and motor control.

The robot can be controlled wirelessly through a web-based dashboard, while its sensors monitor dust levels and nearby obstacles. A separate ESP32-CAM module provides visual monitoring through its own camera interface.

## 🎯 Project Objectives

- Develop a compact robotic prototype for AC duct inspection and cleaning.
- Implement wireless movement control using ESP8266.
- Monitor dust levels using a dust sensor.
- Automate brush activation based on dust detection.
- Detect nearby obstacles using an ultrasonic sensor.
- Implement live camera monitoring using ESP32-CAM.
- Develop web-based interfaces for remote control and monitoring.

## ⚙️ Hardware Components

| Component | Application |
|---|---|
| ESP8266 NodeMCU | Main robot controller |
| ESP32-CAM | Camera-based visual monitoring |
| L298N Motor Driver | DC motor control |
| DC Geared Motors | Robot movement |
| Four-Wheel Chassis | Mechanical platform |
| Dust Sensor | Dust level detection |
| Ultrasonic Sensor | Obstacle detection |
| Relay Module | Brush motor control |
| Buzzer | Audible alerts |
| Battery | Power supply |

## 🧠 System Architecture

The prototype consists of two independently operating subsystems.

### 1. Robot Control System – ESP8266 NodeMCU

The ESP8266 acts as the primary controller for robot movement and sensor-based operations.

Its functions include:

- Four-direction movement control.
- Wireless communication through a Wi-Fi access point.
- Dust level monitoring.
- Automatic and manual brush control.
- Ultrasonic obstacle detection.
- Buzzer-based warning system.
- Web-based robot control dashboard.

### 2. Camera Monitoring System – ESP32-CAM

The ESP32-CAM operates independently from the NodeMCU control system.

Its functions include:

- Live visual monitoring.
- Camera streaming through a separate web server.
- Wireless access to the camera interface.
- Remote viewing through a phone or computer.

Both subsystems use separate wireless connections and web interfaces.

## 🔄 Working Principle

### 1. Wireless Robot Movement

The ESP8266 creates a Wi-Fi access point and hosts a web-based control dashboard.

The user can control the robot in four directions:

- Forward
- Backward
- Left
- Right

A stop function is also provided. The robot moves while the movement button is held and stops when it is released.

### 2. Dust Detection and Automatic Cleaning

The dust sensor continuously monitors the surrounding dust level.

A predefined threshold of **350 ADC** is used.

When the sensor reading reaches or exceeds this threshold:

- The brush motor is activated through a relay.
- The buzzer is activated for 5 seconds.

The dashboard also provides manual brush ON/OFF controls and an automatic operating mode.

### 3. Ultrasonic Obstacle Detection

An ultrasonic sensor measures the distance between the robot and nearby objects.

When an object is detected within **5 cm**, the system:

- Activates the buzzer.
- Displays an obstacle warning on the dashboard.
- Updates the measured distance.

### 4. Camera-Based Visual Monitoring

The ESP32-CAM provides a separate camera interface for viewing the surroundings of the robot.

This allows the user to monitor the duct environment visually while operating the prototype.

## 💻 Software and Technologies

- Arduino IDE
- Embedded C/C++
- ESP8266 Wi-Fi
- ESP32-CAM
- HTML
- CSS
- JavaScript
- Web Server Communication

## 📊 Web-Based Dashboard

The ESP8266 hosts a responsive web dashboard that provides:

| Parameter | Function |
|---|---|
| Movement Control | Forward, backward, left and right |
| Brush Control | Manual ON/OFF and automatic mode |
| Dust Monitoring | Displays real-time ADC readings |
| Distance Monitoring | Displays ultrasonic sensor readings |
| Obstacle Alert | Displays warning when an object is detected |
| Buzzer Status | Displays alert status |

The ESP32-CAM provides a separate interface for camera streaming.

## 🔌 Pin Configuration – ESP8266

| Component | NodeMCU Pin |
|---|---|
| L298N IN1 | D0 |
| L298N IN2 | D1 |
| L298N IN3 | D2 |
| L298N IN4 | D3 |
| Brush Relay | D5 |
| Dust Sensor LED | D6 |
| Dust Sensor Analog Output | A0 |
| Ultrasonic TRIG | D7 |
| Ultrasonic ECHO | D4 |
| Buzzer Relay | D8 |

## 📁 Repository Structure

```text
AC-Duct-Cleaning-Robot-Prototype/
│
├── README.md
│
├── Code/
│   ├── NodeMCU_Robot_Control/
│   │   └── NodeMCU_Robot_Control.ino
│   │
│   └── ESP32_CAM/
│       └── ESP32_CAM_Code.ino
│
├── Images/
│   ├── prototype.jpg
│   ├── hardware_setup.jpg
│   ├── robot_dashboard.jpg
│   └── camera_dashboard.jpg
│
└── Documentation/
    ├── Block_Diagram.png
    └── Project_Report.pdf
```

## 🚀 Project Status

**Prototype Developed**

The project demonstrates the practical implementation of embedded systems, wireless communication, sensor integration, motor control and camera-based monitoring.

The movement control and camera monitoring systems operate independently.

## 🔮 Future Improvements

- Integration of both control and camera systems into a unified interface.
- Improved autonomous navigation inside ducts.
- Machine learning-based dust monitoring.
- Improved dust collection and cleaning mechanism.
- Enhanced obstacle avoidance.
- Improved battery management and system integration.

## 👨‍💻 Author

**Pranav Pandey**

Electronics and Communication Engineering  
VIT Chennai

---

*This project was developed as an engineering prototype to explore the application of embedded systems and IoT technologies in automated AC duct inspection and cleaning.*
