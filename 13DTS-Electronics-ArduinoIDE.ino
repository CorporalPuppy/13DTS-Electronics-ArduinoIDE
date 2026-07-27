// Credits to randomnerdtutorials.com 
#include <WiFi.h>
#include <Keypad.h>
#include "pitches.h"

const int redLedPin = 4;
const int greenLedPin = 16;
const int redButtonPin = 5;
const int blueButtonPin = 17;

const int buzzerPin = 34;

// Buzzer
int customMelody[] = {
  NOTE_C4, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_G3, 0, NOTE_B3, NOTE_C4
};
int customNoteDurations[] = {
  4, 8, 8, 4, 4, 4, 4, 4
};

//Keypad
const byte ROWS = 4; // number of rows
const byte COLS = 4; // number of columns
char keys[ROWS][COLS] = {
{'1','2','3', 'A'},
{'4','5','6', 'B'},
{'7','8','9', 'C'},
{'*','0','#', 'D'}
};

byte colPins[ROWS] = {26, 25, 33, 32}; // row pinouts of the keypad R1 = D8, R2 = D7, R3 = D6, R4 = D5
byte rowPins[COLS] = {13, 12, 14, 27};    // column pinouts of the keypad C1 = D4, C2 = D3, C3 = D2
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

unsigned long currentTime = millis();

// Button Debounce
int blueButtonState = LOW;
int redButtonState = LOW;
int lastBlueButtonState = LOW;
int lastRedButtonState = LOW;

unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 100;

String numpadInput = "";


//Functions
void setup() {
  Serial.begin(9600);
  
  // LED & Button Setups
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(blueButtonPin, INPUT_PULLDOWN);
  pinMode(redButtonPin, INPUT_PULLDOWN);

  playBuzzer(customMelody, customNoteDurations);

  Serial.println("starting");
}


void loop() {
  char key = keypad.getKey();
  if (key != NO_KEY){
    if (key == '*'){
      numpadInput = "";
      Serial.println("cleared");
    } else if (key == '#'){
      Serial.print("submitted: ");
      Serial.println(numpadInput);
      numpadInput = "";
    } else {
      numpadInput += key;
      Serial.println(numpadInput);
    }
  }
}


void playBuzzer(int melody[], int noteDurations[]){
  for (int thisNote = 0; thisNote < 8; thisNote++) {
    int noteDuration = 1000 / noteDurations[thisNote];
    tone(buzzerPin, melody[thisNote], noteDuration);  

    int pauseBetweenNotes = noteDuration * 1.30;
    delay(pauseBetweenNotes);
    noTone(buzzerPin);
  }
  Serial.println("ran");
}


void debounceButton(int buttonPin, int lastButtonState, int buttonState, int lastDebounceTime, int debounceDelay){
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonState){
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state:

    // if the button state has changed:
    if (reading != buttonState) {
      buttonState = reading;

      Serial.println("button pressed");
    }
  }
}