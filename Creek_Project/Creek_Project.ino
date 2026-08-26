/**************************************************************************/
// Name:    Alijah Rosner
// Email:   alijahrosner@gmail.com
// Purpose: Created for the Newtown Creek Alliance marsh project headed by
//          Gus Perry and Alijah Rosner to simulate tide flow.
/**************************************************************************/
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

// pins
const int resetButtonPin = 2;
const int drainPin = 10; 
const int pumpPin = 8;

// in milliseconds
// add ability to increment/decrement durations;
const unsigned long MINUTE = 60000;
const unsigned long HOUR = 60 * MINUTE; 

const unsigned long PUMP_DURATION = HOUR;
const unsigned long IDLE_DURATION = (7 * HOUR) + (25 * MINUTE);
const unsigned long DRAIN_DURATION = 4 * HOUR;
const unsigned long TOTAL_CYCLE = PUMP_DURATION + IDLE_DURATION + DRAIN_DURATION;

// used to reset when button is pressed
unsigned long cycleStartTime = 0;

// was button pressed?
unsigned int resetButtonState = 0;

// our lcd screen
hd44780_I2Cexp lcd;

// our programs current state
enum State{
  IDLE,
  PUMP,
  DRAIN
};

State currState;

void setup() {
  // set up button to be read by program
  pinMode(resetButtonPin, INPUT_PULLUP);
  pinMode(pumpPin, OUTPUT);
  pinMode(drainPin, OUTPUT);

  cycleStartTime = millis();

  // lcd set up
  lcd.begin(20,4);
  Serial.begin(9600);
}

void loop() {
  // used to reset and loop over consistently
  unsigned long elapsed = millis() - cycleStartTime;

  if (elapsed >= TOTAL_CYCLE)
  {
    cycleStartTime += TOTAL_CYCLE;
    elapsed -= TOTAL_CYCLE;
  }

  // if we aren't done pumping - well baby you better pump
  if (elapsed < PUMP_DURATION)
  {
    currState = PUMP;
  }
  else if (elapsed < PUMP_DURATION + IDLE_DURATION)
  {
    currState = IDLE;
  }
  else
  {
    currState = DRAIN;
  }

  unsigned long stateElapsed = 0;
  unsigned long remaining = 0;
  char timeBuffer[20];

  switch (currState)
  {
    case IDLE:
    {
      stateElapsed = elapsed - PUMP_DURATION;
      remaining = IDLE_DURATION - stateElapsed;

      writeToLCD(5, 0, "IDLE STATE");

      digitalWrite(pumpPin, LOW);
      digitalWrite(drainPin, LOW);
      break;
    }
    case PUMP:
    {
      stateElapsed = elapsed;
      remaining = PUMP_DURATION - stateElapsed;


      digitalWrite(pumpPin, HIGH);
      digitalWrite(drainPin, LOW);

      writeToLCD(5, 0, "PUMP STATE");
      break;
    }
    case DRAIN:
    {
      stateElapsed = elapsed - PUMP_DURATION - IDLE_DURATION;
      remaining = DRAIN_DURATION - stateElapsed; 


      digitalWrite(pumpPin, LOW);
      digitalWrite(drainPin, HIGH);

      writeToLCD(5, 0, "FLOW STATE");
      break;
    }
  }

  if ((long)remaining < 0)
  {
    remaining = 0;
  }

  calculateTimeRemaining(remaining, timeBuffer);
  
  writeToLCD(0, 1, timeBuffer);
  writeToLCD(0, 3, "NewtownCreekAlliance");
  Serial.println(timeBuffer);

}

void calculateTimeRemaining(unsigned long remaining, char* buffer)
{ 
  unsigned long seconds = remaining / 1000;

  unsigned int hours = seconds / 3600;
  unsigned int minutes = (seconds % 3600) / 60;
  unsigned int secs = seconds % 60;
  sprintf(buffer, "Remaining:  %02u:%02u:%02u", hours, minutes, secs);
}

void writeToLCD(int col, int row, const char* string)
{

  lcd.setCursor(col, row);
  lcd.print(string);
}
