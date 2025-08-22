# Line Following Robot - Arduino Project

An autonomous line-following robot built with Arduino, IR sensors, and motor control for real-time path navigation.

## 🚀 Features

- **Autonomous Navigation**: Follows black lines on white surfaces automatically
- **PID Control**: Advanced Proportional-Integral-Derivative control for smooth movement
- **Real-time Sensing**: Dual IR sensors for accurate line detection
- **Differential Drive**: Independent control of left and right motors
- **Configurable Parameters**: Easily adjustable speed, sensitivity, and control constants
- **Built-in Calibration**: Automatic sensor calibration for optimal performance

## 🛠️ Hardware Requirements

### Core Components
- **Arduino Board**: Uno, Nano, or Mega
- **IR Sensors**: 2x TCRT5000 or similar infrared line sensors
- **Motor Driver**: L298N dual H-bridge motor driver
- **DC Motors**: 2x 6V-12V DC motors with wheels
- **Power Supply**: 6V-12V battery pack (LiPo recommended)
- **Chassis**: Robot chassis with mounting holes

### Optional Components
- **Battery Holder**: For secure battery mounting
- **Switch**: Power on/off switch
- **LED Indicators**: Status and debugging LEDs
- **Breadboard**: For prototyping and testing

## 🔌 Pin Connections

| Component | Arduino Pin | Function |
|-----------|-------------|----------|
| Left IR Sensor | A0 | Analog input |
| Right IR Sensor | A1 | Analog input |
| Left Motor PWM | D5 | Speed control |
| Left Motor DIR | D6 | Direction control |
| Left Motor EN | D4 | Enable control |
| Right Motor PWM | D9 | Speed control |
| Right Motor DIR | D10 | Direction control |
| Right Motor EN | D7 | Enable control |

## 📋 Circuit Diagram

```
Arduino Uno/Nano/Mega
    │
    ├── A0 ── Left IR Sensor
    ├── A1 ── Right IR Sensor
    ├── D4 ── Left Motor Enable
    ├── D5 ── Left Motor PWM
    ├── D6 ── Left Motor Direction
    ├── D7 ── Right Motor Enable
    ├── D9 ── Right Motor PWM
    └── D10 ── Right Motor Direction

L298N Motor Driver
    │
    ├── IN1 ── D6 (Left Direction)
    ├── IN2 ── D5 (Left PWM)
    ├── ENA ── D4 (Left Enable)
    ├── IN3 ── D10 (Right Direction)
    ├── IN4 ── D9 (Right PWM)
    └── ENB ── D7 (Right Enable)
```

## 🚀 Getting Started

### 1. Hardware Assembly
1. Mount the Arduino board on the robot chassis
2. Connect IR sensors to analog pins A0 and A1
3. Wire the L298N motor driver according to the pin connections
4. Connect DC motors to the motor driver outputs
5. Mount the battery pack and connect power

### 2. Software Setup
1. Open Arduino IDE
2. Load the `line_following_robot.ino` file
3. Select your Arduino board and port
4. Upload the code to your Arduino

### 3. Testing and Calibration
1. Place the robot on a white surface
2. Open Serial Monitor (9600 baud)
3. Uncomment the `calibrateSensors()` line in setup()
4. Follow the calibration prompts
5. Test on a simple line course

## ⚙️ Configuration

### Speed Settings
```cpp
#define BASE_SPEED 150       // Base motor speed (0-255)
#define TURN_SPEED 120       // Speed when turning (0-255)
#define STOP_SPEED 0         // Stop speed
```

### PID Control Constants
```cpp
#define KP 2.0               // Proportional gain
#define KI 0.1               // Integral gain
#define KD 1.0               // Derivative gain
```

### Sensor Threshold
```cpp
#define IR_THRESHOLD 500     // Adjust based on your sensors
```

## 🔧 Troubleshooting

### Common Issues

**Robot doesn't move:**
- Check motor connections
- Verify power supply voltage
- Ensure enable pins are HIGH

**Robot moves erratically:**
- Adjust PID constants
- Check sensor mounting height
- Calibrate sensors

**Robot doesn't follow line:**
- Adjust IR_THRESHOLD value
- Check sensor alignment
- Verify line contrast

### Performance Optimization

1. **Fine-tune PID constants** for your specific robot
2. **Adjust sensor height** for optimal detection
3. **Use high-contrast lines** (black on white)
4. **Ensure smooth surface** for consistent movement

## 📚 How It Works

### Line Detection
The robot uses two IR sensors to detect the difference between the line (black) and surface (white). IR sensors emit infrared light and measure the reflected intensity.

### PID Control
- **Proportional (P)**: Responds to current error
- **Integral (I)**: Accumulates error over time
- **Derivative (D)**: Responds to rate of error change

### Motor Control
The robot uses differential drive, where the left and right wheels can rotate at different speeds, allowing the robot to turn smoothly while following the line.

## 🎯 Advanced Features

### Sensor Calibration
The built-in calibration function automatically determines optimal threshold values for your specific sensors and surface conditions.

### Debug Output
Serial monitor provides real-time feedback on:
- Sensor readings
- Error calculations
- PID outputs
- Motor speeds

### Modular Design
The code is structured for easy modification and extension, making it simple to add features like:
- Obstacle avoidance
- Multiple line detection
- Speed control
- Bluetooth control

## 🔮 Future Enhancements

- **Bluetooth Control**: Add remote control capability
- **Obstacle Avoidance**: Integrate ultrasonic sensors
- **Multiple Lines**: Support for complex track layouts
- **Speed Control**: Variable speed based on track complexity
- **Data Logging**: Record performance metrics

## 📖 Code Structure

```
line_following_robot.ino
├── Pin definitions
├── Constants and variables
├── Main functions (setup, loop)
├── Sensor functions (readIRSensors, calculateError)
├── Control functions (applyPIDControl, setMotorSpeed)
├── Movement functions (moveForward, turnLeft, etc.)
└── Utility functions (calibrateSensors)
```

## 🤝 Contributing

Feel free to contribute improvements, bug fixes, or new features! Some areas that could use enhancement:

- Additional sensor support
- Improved PID algorithms
- Better error handling
- Documentation improvements

## 📄 License

This project is open source and available under the MIT License.

## 👨‍💻 Author

**Mohammed Nazeef** - Web Developer & IoT Enthusiast

- GitHub: [@nazeefnaji](https://github.com/nazeefnaji)
- Email: nazeefnaji@gmail.com

## 🙏 Acknowledgments

- Arduino community for excellent documentation
- Open source motor control libraries
- Fellow robotics enthusiasts for inspiration

---

**Happy Building! 🤖✨**
