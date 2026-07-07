## DT-10 Drop Tower: Data Acquisition & Bayesian Analysis

This is the open-source repository for the DT-10 Drop Tower project. This repository contains the complete software suite used to test hardware Arduino microcontroller, as well as capture, log, and analyze high-resolution kinematic data for physics experiments involving freefall and aerodynamic drag.

By utilizing a LiDAR-Lite v3HP sensor over a Bluetooth Low Energy (BLE) connection and applying Bayesian regression models via PyMC, this system accurately calculates the characteristic time ($\tau$) and Drag Coefficient ($C_d$) of falling objects while rigorously quantifying measurement uncertainty.

There are 3 main folders: LIDARLite_v3HP, V-Gate, Data_Analysis

# LIDARLite_v3HP
Arduino Firmware (C++): 
LIDARLite_v3HP_BLE.ino: Stream the distance over BLE, used with the python file LIDARLite_v3HP_BLE.py
LIDARLite_v3HP_Distance.ino: Display the distance 
LIDARLite_v3HP_Rate test.ino: Use for rate test 
Python
LIDARLite_v3HP_BLE.py: Display the distance stream over BLE

# V-Gate
V-Gate_Laser_VBelocity_Test.ino: Display the velocity with the V-Gate setup

# Data_Analysis

🔬 Project Architecture

The system is divided into three main components:

Arduino Firmware (C++): Handles real-time hardware control. It triggers the drop release mechanism, streams continuous LiDAR distance measurements at 100Hz, and sends exact release sync-markers over BLE.

Data Logger (Python): An asynchronous BLE client that listens to the Arduino, records the sensor stream, and safely exports the aligned time-series data to Excel.

Bayesian Analyzer (Python): A data processing script that ingests the Excel data and uses Markov Chain Monte Carlo (MCMC) sampling to fit a theoretical kinematic curve with air resistance, outputting mean values and 94% High Density Intervals (HDI) for $C_d$.

🛠️ Hardware Requirements

DT-10 Drop Tower Structure

Microcontroller: BLE-capable Arduino (e.g., Arduino Nano 33 BLE, Arduino Uno R4 WiFi, or ESP32).

Distance Sensor: Garmin LiDAR-Lite v3HP (Operating via I2C at 400kHz).

Release Mechanism: Selenoid.

Test Objects: e.g., 4-inch spherical weights (Mass: ~0.050 kg).

💻 Software Setup & Dependencies

Arduino Environment

Install the Arduino IDE.

Install the necessary libraries via the Library Manager:

ArduinoBLE

LIDARLite

Python Environment

Ensure you have Python 3.9+ installed. It is highly recommended to use a virtual environment (like Anaconda or venv). Install the required dependencies:

pip install bleak pandas openpyxl numpy matplotlib pymc arviz

🚀 Usage Guide

1. Hardware Setup

2. Data Collection




