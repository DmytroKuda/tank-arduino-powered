# 🛠️ Arduino RC Tank with Turret & Sound System

An Arduino-powered RC tank featuring custom IR control, dual-motor chassis and turret driving, animated LED lighting, and realistic audio effects.

---

## 📸 Media & Demo

| Tank Preview | Turret & Chassis View |
| :---: | :---: |
| ![Tank Preview 1](media/img1.jpg) | ![Tank Preview 2](media/img2.jpg) |

### 📹 Video Showcase

[Click here to watch the local video file](media/video_3_stage.mp4)

▶️ **[Watch on YouTube: Arduino RC Tank Detailed Guide](https://youtu.be/iRUeUoNkvk4)**

---

## ✨ Features

- **Chassis Drive Control:** Smooth IR-controlled movement (Forward, Backward, Left, Right, Stop).
- **Turret Control:** PWM speed-controlled turret rotation (Left, Right, Stop).
- **Dynamic Sound Engine:**
  - Idle engine sound playing on startup and when stopped.
  - Acceleration/moving engine sound during movement.
  - Turret rotation sound when aiming.
  - Cannon shooting sound effect with dynamic background audio restoration.
- **Full Lighting System:**
  - Toggleable Main Headlights.
  - Reverse indicator lights.
  - Automated timed stop lights (brake lights).
  - Non-blocking asynchronous blinking turn signals (Left/Right indicators).

---

## 🔧 Build Process & Assembly

Here is a look at the assembly stages and internal wiring setup:

![Assembly Stage 1](media/img3.jpg)

![Assembly Stage 2](media/img4.jpg)

![Assembly Stage 3](media/img5.jpg)

---

## 🧰 Hardware Requirements

- **Microcontroller:** Arduino Uno / Nano / Mega
- **Audio:** DFPlayer Mini MP3 Module + 8Ω Speaker + MicroSD Card
- **Control:** IR Receiver (e.g., VS1838B) + IR Remote Controller
- **Motors & Drivers:** L298N / L293D Dual H-Bridge Motor Drivers + DC Gear Motors
- **Lighting:** LEDs (Headlights, Turn signals, Brake light, Reverse light)

---

## 🔌 Pin Mapping

| Component | Arduino Pin | Description |
| :--- | :--- | :--- |
| **IR Receiver** | Pin 8 | IR Sensor Data |
| **DFPlayer RX/TX** | Pin 11 (TX), Pin 12 (RX) | SoftwareSerial Audio Interface |
| **Motor Drive IN1-IN4** | Pins 3, 5, 6, 9 | Main Chassis Motors |
| **Turret Drive IN1T, IN2T**| Pins 4, 7 | Turret Rotation Motors |
| **Turret Speed (Enable)**| Pin 10 | PWM Speed Control |
| **Left Indicator LED** | Analog Pin A0 | Blinking Turn Signal |
| **Right Indicator LED**| Analog Pin A1 | Blinking Turn Signal |
| **Stop Light LED** | Analog Pin A2 | Timed Brake Light |
| **Reverse Light LED** | Analog Pin A3 | Rear Backing Light |
| **Headlights LED** | Analog Pin A4 | Main Front Lights |

---

## 📁 SD Card Audio File Setup

Format your MicroSD card to **FAT32** and organize files into a folder named `01` or place them in the root directory formatted as follows:

```text
SD Card/
└── 01/
    ├── 0001.mp3  # Engine Idling Sound
    ├── 0002.mp3  # Engine Moving Sound
    ├── 0003.mp3  # Cannon Shooting Sound
    └── 0004.mp3  # Turret Rotation Sound