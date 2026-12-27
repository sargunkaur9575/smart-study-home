
#include <Servo.h>

// Servo motors
Servo blindServo;
Servo ventServo;

// Sensor pins
const int pirPin = 2;
const int tempPin = 3;
const int ldrPin = A0;

// Output pins
const int ledPin = 5;
const int fanPin = 6;
const int blindPin = 9;
const int ventPin = 10;

// Light thresholds
int lightThreshold = 650;

// Blind positions
const int OPEN_POSITION = 0;
const int PARTIAL_POSITION = 45;
const int CLOSED_POSITION = 90;

// Servo movement speeds
const int blindDelay = 15;
const int ventDelay = 8;

// Current servo positions
int blindPosition = PARTIAL_POSITION;
int ventPosition = 0;

// Master mode
bool manualMode = false;

// Occupancy timer
unsigned long lastMotionTime = 0;
const unsigned long occupancyTimeout = 5000;

bool motionDetectedOnce = false;
bool previousOccupied = false;


// Move servo gradually
void moveServoSlowly(Servo &motor, int &currentPosition,
                     int targetPosition, int movementDelay)
{
  if (currentPosition < targetPosition)
  {
    for (int angle = currentPosition; angle <= targetPosition; angle++)
    {
      motor.write(angle);
      delay(movementDelay);
    }
  }
  else
  {
    for (int angle = currentPosition; angle >= targetPosition; angle--)
    {
      motor.write(angle);
      delay(movementDelay);
    }
  }

  currentPosition = targetPosition;
}


// Automatic blind control using LDR
void automaticBlind(int lightValue)
{
  int partialThreshold = 550;
  int closeThreshold = lightThreshold;

  if (blindPosition == OPEN_POSITION)
  {
    if (lightValue >= partialThreshold)
    {
      moveServoSlowly(blindServo, blindPosition,
                      PARTIAL_POSITION, blindDelay);
    }
  }

  else if (blindPosition == PARTIAL_POSITION)
  {
    if (lightValue < partialThreshold - 50)
    {
      moveServoSlowly(blindServo, blindPosition,
                      OPEN_POSITION, blindDelay);
    }
    else if (lightValue >= closeThreshold)
    {
      moveServoSlowly(blindServo, blindPosition,
                      CLOSED_POSITION, blindDelay);
    }
  }

  else if (blindPosition == CLOSED_POSITION)
  {
    if (lightValue < closeThreshold - 50)
    {
      moveServoSlowly(blindServo, blindPosition,
                      PARTIAL_POSITION, blindDelay);
    }
  }
}


// Read commands from Serial Monitor or Linux
void readCommand()
{
  if (Serial.available() > 0)
  {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();

    // Master mode commands
    if (command == "MANUAL")
    {
      manualMode = true;
      Serial.println("SYSTEM CHANGED TO MANUAL MODE");
    }

    else if (command == "AUTO")
    {
      manualMode = false;
      Serial.println("SYSTEM CHANGED TO AUTOMATIC MODE");
    }

    // Change light threshold
    else if (command.startsWith("THRESHOLD "))
    {
      int newThreshold = command.substring(10).toInt();

      if (newThreshold >= 350 && newThreshold <= 1023)
      {
        lightThreshold = newThreshold;

        Serial.print("NEW LIGHT THRESHOLD: ");
        Serial.println(lightThreshold);
      }
      else
      {
        Serial.println("INVALID THRESHOLD");
      }
    }

    // Manual controls
    else if (manualMode)
    {
      if (command == "OPEN")
      {
        moveServoSlowly(blindServo, blindPosition,
                        OPEN_POSITION, blindDelay);

        Serial.println("BLIND FULLY OPEN");
      }

      else if (command == "PARTIAL")
      {
        moveServoSlowly(blindServo, blindPosition,
                        PARTIAL_POSITION, blindDelay);

        Serial.println("BLIND PARTIALLY CLOSED");
      }

      else if (command == "CLOSE")
      {
        moveServoSlowly(blindServo, blindPosition,
                        CLOSED_POSITION, blindDelay);

        Serial.println("BLIND FULLY CLOSED");
      }

      else if (command == "FAN ON")
      {
        digitalWrite(fanPin, HIGH);
        Serial.println("FAN ON");
      }

      else if (command == "FAN OFF")
      {
        digitalWrite(fanPin, LOW);
        Serial.println("FAN OFF");
      }

      else if (command == "VENT OPEN")
      {
        moveServoSlowly(ventServo, ventPosition,
                        90, ventDelay);

        Serial.println("VENTILATION OPEN");
      }

      else if (command == "VENT CLOSE")
      {
        moveServoSlowly(ventServo, ventPosition,
                        0, ventDelay);

        Serial.println("VENTILATION CLOSED");
      }

      else
      {
        Serial.println("INVALID MANUAL COMMAND");
      }
    }

    else
    {
      Serial.println("SEND MANUAL FIRST TO USE MANUAL CONTROLS");
    }
  }
}


void setup()
{
  Serial.begin(9600);

  pinMode(pirPin, INPUT);
  pinMode(tempPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(fanPin, OUTPUT);

  blindServo.attach(blindPin);
  ventServo.attach(ventPin);

  blindServo.write(blindPosition);
  ventServo.write(ventPosition);

  digitalWrite(ledPin, LOW);
  digitalWrite(fanPin, LOW);

  manualMode = false;

  Serial.println("SMART STUDY ROOM STARTED");
  Serial.println("ALL SYSTEMS IN AUTOMATIC MODE");
  Serial.println("SEND MANUAL TO CONTROL THE SYSTEM");
}


void loop()
{
  // Read commands
  readCommand();

  // Read sensors
  int motion = digitalRead(pirPin);
  int lightValue = analogRead(ldrPin);
  int temperatureState = digitalRead(tempPin);

  // Check motion
  if (motion == HIGH)
  {
    lastMotionTime = millis();
    motionDetectedOnce = true;
  }

  // Check room occupancy
  bool occupied = motionDetectedOnce &&
                  (millis() - lastMotionTime < occupancyTimeout);

  // PIR controls LED automatically in both modes
  if (occupied)
  {
    digitalWrite(ledPin, HIGH);
  }
  else
  {
    digitalWrite(ledPin, LOW);
  }

  // Automatic control of the system
  if (!manualMode)
  {
    // Blind controlled by LDR
    automaticBlind(lightValue);

    // Fan and ventilation controlled by NTC
    if (temperatureState == LOW)
    {
      moveServoSlowly(ventServo, ventPosition,
                      90, ventDelay);

      digitalWrite(fanPin, HIGH);
    }
    else
    {
      moveServoSlowly(ventServo, ventPosition,
                      0, ventDelay);

      digitalWrite(fanPin, LOW);
    }
  }

  // Display system information
  Serial.print("Mode: ");
  Serial.print(manualMode ? "MANUAL" : "AUTOMATIC");

  Serial.print(" | Motion: ");
  Serial.print(motion == HIGH ? "Detected" : "Not Detected");

  Serial.print(" | Room: ");
  Serial.print(occupied ? "Occupied" : "Unoccupied");

  Serial.print(" | Light: ");
  Serial.print(lightValue);

  Serial.print(" | Temperature: ");
  Serial.print(temperatureState == LOW ? "Threshold Crossed" : "Normal");

  Serial.print(" | Blind: ");
  Serial.print(blindPosition);

  Serial.print(" | Fan: ");
  Serial.print(digitalRead(fanPin) == HIGH ? "ON" : "OFF");

  Serial.print(" | Vent: ");
  Serial.println(ventPosition);

  // Display room status changes
  if (occupied != previousOccupied)
  {
    Serial.println(occupied ? "ROOM ACTIVATED" : "ROOM DEACTIVATED");
    previousOccupied = occupied;
  }

  delay(500);
}
