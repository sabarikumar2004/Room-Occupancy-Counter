#include <LiquidCrystal.h>

// ==================================================
// LCD Connections
// ==================================================
const int rs = 13;
const int en = 12;
const int d4 = 11;
const int d5 = 10;
const int d6 = 9;
const int d7 = 8;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// ==================================================
// IR Sensor Connections
// ==================================================
const int entrySensor = 7;
const int exitSensor = 6;

// ==================================================
// LED Connections
// ==================================================
const int redLED = 5;
const int greenLED = 4;

// ==================================================
// Occupancy Settings
// ==================================================
int peopleCount = 0;
const int maxOccupancy = 10;

// ==================================================
// Sensor Sequence States
// ==================================================
enum SensorState
{
  IDLE,
  ENTRY_DETECTED,
  EXIT_DETECTED
};

SensorState state = IDLE;

// Timeout for incomplete sensor sequence
unsigned long sequenceStartTime = 0;
const unsigned long sequenceTimeout = 2000;

// ==================================================
// Setup
// ==================================================
void setup()
{
  // Initialize LCD
  lcd.begin(16, 2);

  // Initialize IR sensors
  // IR sensors are assumed to be Active LOW
  pinMode(entrySensor, INPUT);
  pinMode(exitSensor, INPUT);

  // Initialize LEDs
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("Room Occupancy");
  lcd.setCursor(0, 1);
  lcd.print("Counter");
  delay(2000);

  // Display initial count
  updateDisplay();
}

// ==================================================
// Main Loop
// ==================================================
void loop()
{
  int entryStatus = digitalRead(entrySensor);
  int exitStatus = digitalRead(exitSensor);

  // ------------------------------------------------
  // IDLE STATE
  // ------------------------------------------------
  if (state == IDLE)
  {
    // Entry sensor detects first
    if (entryStatus == LOW)
    {
      state = ENTRY_DETECTED;
      sequenceStartTime = millis();
      delay(100);
    }

    // Exit sensor detects first
    else if (exitStatus == LOW)
    {
      state = EXIT_DETECTED;
      sequenceStartTime = millis();
      delay(100);
    }
  }

  // ------------------------------------------------
  // ENTRY SEQUENCE
  // Entry Sensor -> Exit Sensor
  // ------------------------------------------------
  else if (state == ENTRY_DETECTED)
  {
    // Exit sensor detects second
    if (exitStatus == LOW)
    {
      if (peopleCount < maxOccupancy)
      {
        peopleCount++;
      }

      updateDisplay();

      // Wait until both sensors are released
      waitForSensorsToRelease();

      state = IDLE;
    }

    // Cancel incomplete sequence after timeout
    else if (millis() - sequenceStartTime > sequenceTimeout)
    {
      state = IDLE;
    }
  }

  // ------------------------------------------------
  // EXIT SEQUENCE
  // Exit Sensor -> Entry Sensor
  // ------------------------------------------------
  else if (state == EXIT_DETECTED)
  {
    // Entry sensor detects second
    if (entryStatus == LOW)
    {
      if (peopleCount > 0)
      {
        peopleCount--;
      }

      updateDisplay();

      // Wait until both sensors are released
      waitForSensorsToRelease();

      state = IDLE;
    }

    // Cancel incomplete sequence after timeout
    else if (millis() - sequenceStartTime > sequenceTimeout)
    {
      state = IDLE;
    }
  }

  delay(20);
}

// ==================================================
// Update LCD and LED Indicators
// ==================================================
void updateDisplay()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("People Count:");

  lcd.setCursor(0, 1);
  lcd.print(peopleCount);

  // Room full
  if (peopleCount >= maxOccupancy)
  {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
  }

  // Room available
  else
  {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
  }
}

// ==================================================
// Wait Until Both IR Sensors Are Released
// ==================================================
void waitForSensorsToRelease()
{
  while (digitalRead(entrySensor) == LOW ||
         digitalRead(exitSensor) == LOW)
  {
    delay(20);
  }
}