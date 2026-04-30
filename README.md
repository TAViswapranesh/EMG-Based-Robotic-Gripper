# EMG-Based Robotic Gripper

This project implements a real-time EMG-controlled robotic gripper using Arduino and ESP32 with ESP-NOW wireless communication.

## 🔧 System Overview

EMG Sensor → Arduino → ESP32 (Sender) → ESP-NOW → ESP32 (Receiver) → Servo → Gripper

## 🚀 Features

- Real-time EMG signal processing
- Noise reduction using filtering and envelope detection
- Hysteresis-based thresholding for stable control
- Low-latency wireless communication using ESP-NOW
- Efficient command transmission (only on change)

## 🧠 Technologies Used

- EMG Sensors
- Arduino Uno (Signal Processing)
- ESP32 (Wireless Communication)
- ESP-NOW Protocol
- EMG Patchy Sensor (Upside Down Labs)
- Servo Motor (MG996R)

## ⚙️ Working

- Muscle contraction → EMG signal generated
- Arduino processes signal → generates command (0/1)
- ESP32 sender transmits command wirelessly
- ESP32 receiver controls servo motor
- Gripper opens/closes accordingly

## 🎥 Demo Video

https://drive.google.com/file/d/1ZXtSY3xzPNljAmJGTCoSYxrm8_z-uTWC/view?usp=drivesdk

## 📄 Research Paper

Available in `/Documents` folder

## 👨‍💻 Author

Viswapranesh
