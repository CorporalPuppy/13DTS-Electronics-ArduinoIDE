// Credits to randomnerdtutorials.com 
#include <WiFi.h>
#include <Keypad.h>
#include "pitches.h"

const int redLedPin = 4;
const int greenLedPin = 16;
const int redButtonPin = 5;
const int blueButtonPin = 17;

const int buzzerPin = 34;

//Keypad
const byte ROWS = 4; // number of rows
const byte COLS = 4; // number of columns
char keys[ROWS][COLS] = {
{'1','2','3', 'A'},
{'4','5','6', 'B'},
{'7','8','9', 'C'},
{'#','0','*', 'D'}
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


//Functions
void setup() {
  Serial.begin(9600);
  Serial.println("starting");
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(blueButtonPin, INPUT_PULLDOWN);
  pinMode(redButtonPin, INPUT_PULLDOWN);
}

void loop() {
  // if (millis()-currentTime > 2000){
  //   if (digitalRead(redLedPin) == LOW){
  //     digitalWrite(redLedPin, HIGH);
  //     digitalWrite(greenLedPin, LOW);
  //   }
  //   else {
  //     digitalWrite(redLedPin, LOW);
  //     digitalWrite(greenLedPin, HIGH);
  //   }
  //   currentTime = millis();
  // }
  // put your main code here, to run repeatedly:

  // unpressed state is 0

  char key = keypad.getKey(); 
  if (key != NO_KEY)
    Serial.println(key);
};

void debounceButton(int buttonPin, int lastButtonState){
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonState){
    lastDebounceTime = millis();
  }

  if ((millis() - )){

  }
}