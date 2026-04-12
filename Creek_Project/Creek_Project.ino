/**************************************************************************/
// Name:    Alijah Rosner
// Email:   alijahrosner@gmail.com
// Purpose: Created for the Newtown Creek Alliancemarsh project headed by
//          Gus Perry and Alijah Rosner to simulate tide flow.
/**************************************************************************/
#include <Wire.h>
// pins
const int resetButtonPin = 2;
const int drainPin;
const int pumpPin = 8;

const int lightButtonPin = 6;

unsigned int lightButtonState = 0;

// in milliseconds
// add ability to increment/decrement durations;
const unsigned long MINUTE = 6;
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
  // set up button to be read by program
  pinMode(resetButtonPin, INPUT_PULLUP);
  pinMode(lightButtonPin, INPUT_PULLUP);
  pinMode(pumpPin, OUTPUT);
  pinMode(drainPin, OUTPUT);

  cycleStartTime = millis();

  Serial.begin(9600);
}

void loop() {

  lightButtonState = digitalRead(lightButtonPin);

  if (lightButtonState == HIGH)
  {
    Serial.println("button off");
    digitalWrite(pumpPin, LOW);

  }
  else
  {
    Serial.println("button on");
    digitalWrite(pumpPin, HIGH);
  }


  // read the value of the button (i.e. are we trying to reset?)
  buttonState = digitalRead(resetButtonPin);
  // if button is pressed
  // if (buttonState == HIGH)
  // {
  //   cycleStartTime = millis();

  //   // question: if we reset in the middle of a pump cycle, do we want to completely drain the tank before actually reseting? or is it a soft reset
  // }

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
  }
  else if (elapsed < PUMP_DURATION + IDLE_DURATION)
  {
    Serial.println("IDLE");
    currState = IDLE;
  }
  else
  {
    Serial.println("DRAIN");
    currState = DRAIN;
  }

  switch (currState)
  {
    case IDLE:
    {
      digitalWrite(pumpPin, LOW);
      digitalWrite(drainPin, LOW);
      delay(IDLE_DURATION);
      break;
    }
    case PUMP:
    {
      digitalWrite(pumpPin, HIGH);
      digitalWrite(drainPin, LOW);
      delay(PUMP_DURATION);
      break;
    }
    case DRAIN:
    {
      digitalWrite(pumpPin, LOW);
      digitalWrite(drainPin, HIGH);
      delay(DRAIN_DURATION);
      break;
    }
  }

}
