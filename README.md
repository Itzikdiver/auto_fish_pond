# Automatic Fish Pond Management System

## Project Overview

This project is a comprehensive automated fish pond management system designed to provide precise control over feeding, water level management, and environmental monitoring. The system consists of multiple Arduino controllers working in coordination with a Raspberry Pi interface to ensure optimal conditions for fish health and growth.

## System Architecture

The system is built with a distributed architecture consisting of:

### Hardware Components

#### Master Arduino (Board A)
- **Primary Controller**: Manages core pond operations including feeding, water level control, and environmental monitoring
- **Sensors**: Temperature sensor (DS18B20), ultrasonic distance sensor, float switch
- **Actuators**: Two servo motors for feeding mechanism, stepper motor for positioning, water pump relay
- **Real-time Clock**: DS1307 RTC module for scheduled operations
- **Alert System**: Buzzer for warnings and notifications

#### Slave Arduino (Board B)
- **Secondary Controller**: Handles remote monitoring and communication
- **Sensors**: LiDAR sensor (VL53L1X) for food level detection, ultrasonic sensor for backup monitoring
- **Communication**: RF transceiver for wireless communication, IR receiver for remote control
- **Alert System**: Buzzer for local notifications

#### Raspberry Pi Control Unit
- **User Interface**: PyQt5-based GUI for system monitoring and control
- **Communication Hub**: RF communication with Arduino controllers
- **Data Logging**: Automatic logging of system events and sensor data
- **Task Management**: Configurable task execution and scheduling

## Key Features

### 🐟 Automated Feeding System
- **Scheduled Feeding**: Automatic feeding every hour from 6 AM to 5 PM
- **Dual-Gate Mechanism**: Two servo motors ensure precise food dispensing
- **Temperature-Based Control**: Feeding is skipped if water temperature is outside optimal range (16°C - 35°C)
- **Manual Override**: Remote control and GUI-based manual feeding options

### 💧 Water Management
- **Level Monitoring**: Float switch detects high water levels
- **Automatic Drainage**: Water pump automatically activates when water level is too high
- **Manual Control**: 10-second water drop cycles can be triggered remotely

### 📊 Environmental Monitoring
- **Temperature Sensing**: Continuous water temperature monitoring with 10-sample averaging
- **Distance Monitoring**: Dual ultrasonic sensors for proximity detection and safety
- **Food Level Detection**: LiDAR sensor monitors food hopper levels
- **Critical Distance Alerts**: Audio warnings when objects are too close to sensors

### 🔧 Remote Control & Communication
- **IR Remote Control**: Feed fish and control water systems remotely
- **RF Communication**: Wireless communication between Arduino boards and Raspberry Pi
- **Serial Communication**: UART communication between master and slave Arduino boards
- **Real-time Feedback**: System status and sensor readings transmitted to control interface

### 📱 User Interface
- **PyQt5 GUI**: Intuitive desktop application for system control
- **Real-time Monitoring**: Live sensor data display and system status
- **Task Configuration**: Customizable system operations through JSON configuration
- **Data Logging**: Automatic logging with timestamp and session management
- **System Testing**: Built-in test routines for all system components

## Project Structure

```
automatic_fish_pond/
├── arduino_side/
│   ├── master/                 # Master Arduino controller
│   │   ├── main_A.cpp         # Main control logic
│   │   └── platformio.ini     # Dependencies and build config
│   └── slave/                 # Slave Arduino controller
│       ├── main_B.cpp         # Monitoring and communication
│       └── platformio.ini     # Dependencies and build config
├── RP_side/                   # Raspberry Pi interface
│   ├── main.ui                # GUI layout file
│   ├── ui_fishPond.py         # Main GUI application
│   ├── src/
│   │   ├── process.py         # Background processing and threading
│   │   ├── rf_receiver.py     # RF communication receiver
│   │   └── rf_transmitter.py  # RF communication transmitter
│   └── utils/
│       └── task.json          # System configuration file
└── README.md
```

## Installation & Setup

### Prerequisites
- **Arduino IDE** or **PlatformIO** for Arduino development
- **Python 3.x** with PyQt5 for Raspberry Pi interface
- **Hardware Components** as listed in the system architecture

### Arduino Setup
1. Install PlatformIO or Arduino IDE
2. Install required libraries (automatically handled by platformio.ini):
   - Time, DS1307RTC, Stepper, Servo
   - OneWire, DallasTemperature
   - IRremote, VL53L1X
   - RF communication libraries

3. Upload `main_A.cpp` to the master Arduino
4. Upload `main_B.cpp` to the slave Arduino

### Raspberry Pi Setup
1. Install Python dependencies:
   ```bash
   pip install PyQt5 rpi-rf
   ```

2. Configure GPIO pins for RF communication
3. Run the GUI application:
   ```bash
   python ui_fishPond.py
   ```

## Configuration

### Feeding Schedule
- **Default Schedule**: Every hour from 6:00 AM to 5:00 PM
- **Temperature Range**: 16°C - 35°C (feeding skipped outside this range)
- **Feed Duration**: 5-second dispensing cycles

### Sensor Thresholds
- **Critical Distance**: 90cm (ultrasonic sensors)
- **Food Level Alert**: 160mm (LiDAR sensor)
- **Water Level**: Managed by float switch

### Communication Settings
- **RF Frequency**: 433/315MHz
- **Baud Rate**: 9600 for all serial communications
- **Stepper Motor**: 200 steps per revolution, 10 RPM

## Operation Modes

### Automatic Mode
- Scheduled feeding based on time and temperature
- Continuous environmental monitoring
- Automatic water level management
- Alert generation for critical conditions

### Manual Mode
- Remote control via IR remote
- GUI-based manual operations
- Individual component testing
- Custom task execution

### Test Mode
- Component functionality verification
- Sensor calibration and testing
- Communication link testing
- System diagnostics

## Safety Features

- **Temperature Monitoring**: Prevents feeding in unsuitable conditions
- **Proximity Detection**: Audio alerts for objects too close to sensors
- **Food Level Monitoring**: Alerts when food hopper needs refilling
- **Water Level Protection**: Automatic drainage to prevent overflow
- **Communication Redundancy**: Multiple communication paths between components

## Data Logging

The system automatically logs:
- Feeding events with timestamps
- Sensor readings and environmental data
- System alerts and warnings
- Communication events between components
- User interactions and manual overrides

Log files are stored with timestamp-based naming for easy tracking and analysis.

## Future Enhancements

- Web-based remote monitoring interface
- Mobile app integration
- Advanced analytics and trending
- Integration with weather data
- Automatic pH and oxygen level monitoring
- Solar power integration for sustainability

## Contributing

This project is designed for educational and personal use. Feel free to adapt and modify the code for your specific pond requirements.

## License

Open source project - modify and use as needed for your automated fish pond system.