# Smart Study Environment

An Arduino-based smart study room prototype designed to improve comfort through automated lighting and ventilation, environmental monitoring and manual control using Linux commands.

## About the Project

The Smart Study Environment is a miniature smart room model that uses sensors and actuators to monitor room conditions and respond automatically. The system can adjust window blinds based on light intensity, control room lighting through motion detection and manage ventilation based on temperature.

It also supports manual control through a Linux terminal, allowing different components to be operated using commands.

## Hardware Components

- Arduino Uno
- LDR Sensor
- PIR Motion Sensor
- NTC Temperature Sensor Module
- Servo Motors (2)
- LED
- DC Fan
- TIP122 Transistor
- Resistors and jumper wires

## Working

The system operates in two modes:

**Automatic Mode**
- LDR detects light intensity and adjusts the window blinds.
- PIR sensor detects movement and controls the LED.
- NTC temperature sensor monitors temperature and controls the ventilation window and DC fan.

**Manual Mode**

The user can send commands through a Linux terminal to control the blinds, fan and ventilation window.

## Linux Integration

Ubuntu Linux was used to communicate with the Arduino through the command line.

Tools and commands used include:
- Arduino CLI for compiling and uploading the program.
- `arduino-cli board list` to identify the connected Arduino.
- `arduino-cli compile` to compile the code.
- `arduino-cli upload` to upload the program.
- `tio` for serial communication between Linux and Arduino.

## Project Images

### Complete Smart Study Room Model

![Final Model]([FINALMODEL.jpeg](https://github.com/sargunkaur9575/smart-study-home/blob/main/FINAL%20MODEL.jpeg))

### Hardware Setup

![Hardware Setup](HARDWARESETUP.jpeg)

## Video Demonstration

[Watch the Smart Study Environment demonstration](https://youtu.be/v65fMgJ1Gvc)

## Project Documentation

The detailed project documentation, including hardware connections, programming, Linux integration, testing and learnings, is available in the PDF uploaded to this repository.

## Learning Outcomes

Through this project, I gained practical experience in:
- Integrating multiple sensors and actuators.
- Arduino programming and automation.
- Linux command-line interaction.
- Serial communication using the tio tool.
- Hardware troubleshooting and testing.

