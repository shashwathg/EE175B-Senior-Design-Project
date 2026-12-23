# Unexploded Weapons Detecting Robot

EE 175A/B Senior Design Project, University of California, Riverside (September 2023 to March 2024)

A robot that searches for landmines with a metal detector. An operator drives it remotely over LoRa radio from a desktop GUI, and the robot sends back camera images and detection results.

<p align="center">
  <img height="320" alt="Robot front view" src="https://github.com/user-attachments/assets/8eca41e7-9d05-4b02-a781-f352735d86d1" />
  <img height="320" alt="Robot side view" src="https://github.com/user-attachments/assets/63e4ee40-76d7-4246-af77-29fbb5c89280" />
</p>

## Features

- **Remote control over LoRa:** drive forward, backward, left and right from a desktop GUI
- **Manual and autonomous modes:** switch modes from the GUI
- **Autonomous obstacle avoidance:** in autonomous mode, the robot drives forward while an HC-SR04 ultrasonic sensor reads more than 100 cm of clear space, and turns away when an obstacle is closer
- **Metal detection with machine learning:** a logistic regression model classifies metal detector voltage readings as "landmine" or "no landmine" in real time
- **Image transmission:** the Raspberry Pi camera captures images and sends them over LoRa to the operator, where they are rebuilt as grayscale images
- **Simulation:** a ROS2 and Gazebo model of the robot for testing (built by a teammate)

## Hardware

- Raspberry Pi 4 with Raspberry Pi camera
- Arduino Uno
- 4 LoRa radio modules: one pair for remote control and one pair for image transmission
- L298N dual H-bridge motor driver and DC motors on a tracked chassis
- HC-SR04 ultrasonic sensor
- Metal detector coil (analog voltage output to the Arduino)
- USB power bank

## Repository structure

| Folder | What it does |
|---|---|
| `Manual Control/` | Arduino code for the operator-side LoRa transceiver and the robot-side receiver, which drives the motors in manual mode and runs ultrasonic obstacle avoidance in autonomous mode |
| `QT Framework/` | C++ Qt desktop GUI with direction buttons and a manual/autonomous mode switch; sends commands to the transceiver Arduino over serial |
| `Metal Detector/` | Arduino code that reads the metal detector voltage, and a Python script that trains a logistic regression model (scikit-learn) and classifies live readings |
| `Sending_Images/` | Python scripts that capture camera frames on the Raspberry Pi, send pixel data over LoRa and rebuild the image on the receiving side |
| `Closed Loop Control/` | Closed-loop motor control test code |
| `ROS2 Virtual Robot Model using Xacro/` | ROS2 robot description and Gazebo simulation |

## My contributions (Shashwath Gunasekaran)

- Wrote the remote control system: the LoRa transceiver and receiver code, motor control, and autonomous obstacle avoidance with the ultrasonic sensor
- Built the Qt GUI for driving the robot and switching between manual and autonomous modes
- Wrote the metal detector code and trained the logistic regression model that classifies readings
- Wrote the LoRa image transmission scripts for the Raspberry Pi camera
- Wired the robot's electronics and tested LoRa control and image transmission up to 50 ft
- Led the 3 person team

## Team

- Shashwath Gunasekaran
- Gilbert Sanchez
- Jacob Osorio
