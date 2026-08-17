Room Occupancy Counter

Overview
The Room Occupancy Counter is an embedded system developed using Arduino Uno with ATmega328P to automatically monitor the number of people entering and leaving a room.
IR sensors are used to detect entry and exit. Based on the sensor detection sequence, the Arduino updates the occupancy count. The current number of people inside the room is displayed in real time on a 16×2 LCD.
LED indicators are also used to indicate the occupancy level.
Features
•	Automatic entry and exit detection
•	Real-time occupancy counting
•	16×2 LCD display
•	LED-based occupancy indication
•	Arduino Uno based control
•	Simple and low-cost embedded implementation
Hardware Components
•	Arduino Uno (ATmega328P)
•	IR Sensor 1 – Entry detection
•	IR Sensor 2 – Exit detection
•	16×2 LCD
•	LEDs
•	Resistors
•	Breadboard
•	Jumper wires
•	5V power supply / USB connection
Software Used
•	Arduino IDE
•	Embedded C / Arduino C
Working Principle
The system uses two IR sensors placed near the entrance of the room.
Entry
When a person enters the room, the entry-side IR sensor detects the person first. The Arduino identifies the entry sequence and increases the occupancy count by one.
Exit
When a person leaves the room, the exit-side IR sensor detects the person first. The Arduino identifies the exit sequence and decreases the occupancy count by one.
The updated occupancy count is continuously displayed on the 16×2 LCD.
LED indicators are used to provide an additional indication of the occupancy level.

System Flow
          Person Enters
                │
                ▼
        ┌───────────────┐
        │   IR Sensors           │
        └───────┬──────┘
                │
                ▼
        ┌──────────────┐
        │ Arduino Uno  │
        │   ATmega328P │
        └───────┬──────┘
                │
        ┌───────┴────────┐
        ▼                ▼
   16×2 LCD         LED Indicators
        │
        ▼
 Occupancy Count
Circuit Connections

The major connections used in the project are:
Component	Arduino Uno
Entry IR Sensor	Digital Input
Exit IR Sensor	Digital Input
16×2 LCD RS	Digital Pin
16×2 LCD E	Digital Pin
16×2 LCD D4–D7	Digital Pins
LED Indicators	Digital Output
The exact pin numbers should match the Arduino code included in this repository.

Project Output
The 16×2 LCD displays the current occupancy count in real time.
Example:
People Count: 05
The LED indicators provide a visual indication of the occupancy level.

Applications
This type of system can be used for:
•	Rooms and classrooms
•	Small offices
•	Laboratories
•	Meeting rooms
•	Libraries
•	Small halls
•	Restricted-access areas

Advantages
•	Simple and low-cost implementation
•	Real-time monitoring
•	Reduces the need for manual counting
•	Easy to modify and expand
•	Suitable for learning embedded systems and sensor interfacing
Future Improvements
The project can be further improved by adding:
•	Maximum occupancy alerts
•	Buzzer indication
•	IoT-based remote monitoring
•	Mobile application integration
•	Data logging
•	Automatic fan or lighting control based on occupancy
 
Author
Sabari

Embedded Systems / Firmware Engineer Fresher
Skills Demonstrated
•	Embedded C / Arduino C
•	Arduino Uno
•	ATmega328P
•	GPIO / Digital I/O
•	IR Sensor Interfacing
•	LCD Interfacing
•	LED Control
•	Embedded System Logic
•	Sensor-Based Counting

