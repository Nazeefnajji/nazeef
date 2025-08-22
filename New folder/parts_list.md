# Line Following Robot - Parts List & Wiring Guide

## 📋 Complete Parts List

### Essential Components
| Component | Quantity | Description | Approx. Cost |
|-----------|----------|-------------|--------------|
| Arduino Uno/Nano | 1 | Main microcontroller | $5-10 |
| IR Sensors (TCRT5000) | 2 | Line detection sensors | $2-4 each |
| L298N Motor Driver | 1 | Dual H-bridge motor controller | $3-6 |
| DC Motors (6V-12V) | 2 | Drive motors with wheels | $5-10 each |
| Robot Chassis | 1 | Base platform with mounting holes | $8-15 |
| Battery Pack (6V-12V) | 1 | Power supply (LiPo recommended) | $10-20 |
| Battery Holder | 1 | Secure battery mounting | $2-4 |
| Jumper Wires | 20+ | Male-to-male and male-to-female | $3-5 |
| Breadboard | 1 | Prototyping and testing | $3-5 |

### Optional Components (Advanced Version)
| Component | Quantity | Description | Approx. Cost |
|-----------|----------|-------------|--------------|
| Ultrasonic Sensor (HC-SR04) | 1 | Obstacle detection | $2-4 |
| Bluetooth Module (HC-05) | 1 | Wireless control | $5-8 |
| LED Indicators | 3 | Status and direction lights | $1-2 |
| Power Switch | 1 | On/off control | $1-2 |
| Voltage Regulator | 1 | Stable power supply | $2-3 |

### Tools & Accessories
| Item | Description | Approx. Cost |
|------|-------------|--------------|
| Soldering Iron | For permanent connections | $15-30 |
| Solder | Lead-free solder wire | $5-10 |
| Wire Strippers | For wire preparation | $5-15 |
| Screwdriver Set | For assembly | $10-20 |
| Multimeter | For testing and debugging | $20-40 |

**Total Estimated Cost: $50-150** (depending on quality and features)

## 🔌 Detailed Wiring Diagram

### Basic Version Wiring

```
Arduino Board
    │
    ├── 5V ────────────────── L298N VCC
    ├── GND ───────────────── L298N GND
    ├── A0 ────────────────── Left IR Sensor Signal
    ├── A1 ────────────────── Right IR Sensor Signal
    ├── D4 ────────────────── L298N ENA (Left Enable)
    ├── D5 ────────────────── L298N IN2 (Left PWM)
    ├── D6 ────────────────── L298N IN1 (Left Direction)
    ├── D7 ────────────────── L298N ENB (Right Enable)
    ├── D9 ────────────────── L298N IN4 (Right PWM)
    └── D10 ───────────────── L298N IN3 (Right Direction)

L298N Motor Driver
    │
    ├── VCC ───────────────── 5V from Arduino
    ├── GND ───────────────── GND from Arduino
    ├── ENA ───────────────── D4 (Left Enable)
    ├── IN1 ───────────────── D6 (Left Direction)
    ├── IN2 ───────────────── D5 (Left PWM)
    ├── OUT1 ──────────────── Left Motor Terminal 1
    ├── OUT2 ──────────────── Left Motor Terminal 2
    ├── ENB ───────────────── D7 (Right Enable)
    ├── IN3 ───────────────── D10 (Right Direction)
    ├── IN4 ───────────────── D9 (Right PWM)
    ├── OUT3 ──────────────── Right Motor Terminal 1
    └── OUT4 ──────────────── Right Motor Terminal 2

IR Sensors
    │
    ├── Left Sensor
    │   ├── VCC ──────────── 5V from Arduino
    │   ├── GND ──────────── GND from Arduino
    │   └── Signal ───────── A0
    │
    └── Right Sensor
        ├── VCC ──────────── 5V from Arduino
        ├── GND ──────────── GND from Arduino
        └── Signal ───────── A1

Power Supply
    │
    ├── Battery Pack (6V-12V)
    │   ├── Positive ─────── L298N VM (Motor Power)
    │   └── Negative ─────── GND (Common Ground)
    │
    └── Arduino Power
        ├── VIN ──────────── 7V-12V from battery
        └── GND ──────────── Common Ground
```

### Advanced Version Additions

```
Ultrasonic Sensor (HC-SR04)
    ├── VCC ──────────────── 5V from Arduino
    ├── GND ──────────────── GND from Arduino
    ├── Trig ─────────────── D2
    └── Echo ─────────────── D3

Bluetooth Module (HC-05)
    ├── VCC ──────────────── 5V from Arduino
    ├── GND ──────────────── GND from Arduino
    ├── TX ───────────────── D1 (Software Serial)
    └── RX ───────────────── D0 (Software Serial)

LED Indicators
    ├── Status LED ────────── D13 (Built-in)
    ├── Left Direction LED ── D11
    └── Right Direction LED ─ D12
```

## 🛠️ Assembly Instructions

### Step 1: Prepare the Chassis
1. Mount Arduino board on the chassis using standoffs
2. Secure the L298N motor driver in place
3. Mount IR sensors at the front, facing downward
4. Position motors and wheels for proper alignment

### Step 2: Wire the Power System
1. Connect battery pack to L298N VM terminal
2. Connect Arduino VIN to battery positive (7V-12V)
3. Connect all GND terminals together (common ground)
4. Add power switch if desired

### Step 3: Connect Sensors
1. Wire IR sensors to analog pins A0 and A1
2. Connect sensor VCC to Arduino 5V
3. Connect sensor GND to common ground
4. Test sensor readings with Serial Monitor

### Step 4: Wire Motor Driver
1. Connect Arduino digital pins to L298N control pins
2. Wire motors to L298N output terminals
3. Ensure proper motor polarity (test rotation direction)
4. Connect enable pins (D4, D7) to L298N

### Step 5: Test and Calibrate
1. Upload code to Arduino
2. Test basic motor movement
3. Calibrate IR sensors
4. Test line following on simple track

## ⚠️ Safety Considerations

### Electrical Safety
- **Voltage Limits**: Never exceed 12V for motor power
- **Current Protection**: Use appropriate wire gauge for motor current
- **Polarity**: Double-check all connections before powering on
- **Fuses**: Consider adding fuses for motor protection

### Mechanical Safety
- **Secure Mounting**: Ensure all components are firmly attached
- **Wheel Clearance**: Check for proper wheel-to-chassis clearance
- **Sensor Height**: Position IR sensors 5-10mm above surface
- **Weight Distribution**: Balance robot for stable operation

### Testing Safety
- **Initial Testing**: Test without wheels first
- **Low Speed**: Start with low motor speeds
- **Supervision**: Always supervise during testing
- **Emergency Stop**: Have a way to quickly power off

## 🔧 Troubleshooting Guide

### Common Wiring Issues

**Motors not moving:**
- Check enable pin connections (D4, D7)
- Verify motor driver power supply
- Test motor connections with multimeter

**Sensors not working:**
- Verify sensor power connections
- Check analog pin assignments
- Test sensor readings in Serial Monitor

**Arduino not responding:**
- Check power supply voltage
- Verify USB connection
- Test with simple LED blink program

### Performance Issues

**Erratic movement:**
- Check sensor mounting height
- Verify line contrast (black on white)
- Adjust PID constants

**Slow response:**
- Increase base motor speed
- Reduce delay in main loop
- Check battery voltage

## 📚 Additional Resources

### Online Resources
- [Arduino Official Documentation](https://www.arduino.cc/reference/)
- [L298N Motor Driver Datasheet](https://www.st.com/resource/en/datasheet/l298.pdf)
- [TCRT5000 IR Sensor Guide](https://www.vishay.com/docs/83760/tcrt5000.pdf)

### Recommended Reading
- "Arduino Robotics" by John-David Warren
- "Make: Electronics" by Charles Platt
- "Robot Building for Beginners" by David Cook

### Community Forums
- [Arduino Forum](https://forum.arduino.cc/)
- [Reddit r/Arduino](https://www.reddit.com/r/arduino/)
- [Stack Overflow Arduino](https://stackoverflow.com/questions/tagged/arduino)

---

**Happy Building! 🤖✨**

*Remember: Start simple, test thoroughly, and have fun learning!*
