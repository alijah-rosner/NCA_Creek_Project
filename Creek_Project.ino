/**************************************************************************/
// Name:    Alijah Rosner
// Email:   alijahrosner@gmail.com
// Purpose: Created for the Newtown Creek Alliancemarsh project headed by 
//          Gus Perry and Alijah Rosner to simulate tide flow.
/**************************************************************************/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
// pins
const int resetButtonPin = 2;
const int drainPin;
const int pumpPin;

LiquidCrystal_I2C lcd(0x27, 20, 4);

// in milliseconds
// add ability to increment/decrement durations;
const unsigned long MINUTE = 60;
const unsigned long PUMP_DURATION = 25 * MINUTE;
const unsigned long IDLE_DURATION = 8 * 60 * MINUTE;
const unsigned long DRAIN_DURATION = 4 * 60 * MINUTE;
const unsigned long TOTAL_CYCLE = PUMP_DURATION + IDLE_DURATION + DRAIN_DURATION;

// used to reset when button is pressed
unsigned long cycleStartTime = 0; 

// was button pressed?
unsigned int buttonState = 0;

// our programs current state
enum State{
  IDLE,
  PUMP,
  DRAIN
};

State currState;

void setup() {

  lcd.init(); // initialize the lcd
  lcd.backlight();

  lcd.setCursor(0, 0);            // move cursor the first row
  lcd.print("LCD 20x4");          // print message at the first row
  lcd.setCursor(0, 1);            // move cursor to the second row
  lcd.print("I2C Address: 0x27"); // print message at the second row
  lcd.setCursor(0, 2);            // move cursor to the third row
  lcd.print("DIYables");          // print message at the third row
  lcd.setCursor(0, 3);            // move cursor to the fourth row
  lcd.print("www.diyables.io");
  // set up button to be read by program
  pinMode(resetButtonPin, INPUT);

  pinMode(pumpPin, OUTPUT);
  pinMode(drainPin, OUTPUT);

  cycleStartTime = millis();

  Serial.begin(9600);
}

void loop() {

  // read the value of the button (i.e. are we trying to reset?)
  buttonState = digitalRead(resetButtonPin);
  // if button is pressed
  if (buttonState == HIGH)
  {
    cycleStartTime = millis();

    // question: if we reset in the middle of a pump cycle, do we want to completely drain the tank before actually reseting? or is it a soft reset
  }

  // used to reset and loop over consistently
  unsigned int elapsed = millis() - cycleStartTime;

  if (elapsed >= TOTAL_CYCLE)
  {
    cycleStartTime = millis();
    elapsed = 0;
  }
  
  // if we aren't done pumping - well baby you better pump
  if (elapsed < PUMP_DURATION)
  {
    Serial.println("PUMP");
    currState = PUMP;
    delay(PUMP_DURATION);
  }
  else if (elapsed < PUMP_DURATION + IDLE_DURATION)
  {
    Serial.println("IDLE");
    currState = IDLE;
    delay(PUMP_DURATION + IDLE_DURATION);
  }
  else
  {
    Serial.println("DRAIN");
    currState = DRAIN;
    delay(DRAIN_DURATION);
  }

  switch (currState)
  {
    case IDLE: 
    {
      digitalWrite(pumpPin, LOW);
      digitalWrite(drainPin, LOW);
      break; 
    }
    case PUMP:
    {
      digitalWrite(pumpPin, HIGH);
      digitalWrite(drainPin, LOW);
      break; 
    }
    case DRAIN:
    {
      digitalWrite(pumpPin, LOW);
      digitalWrite(drainPin, HIGH);
      break;
    }
  }

}
