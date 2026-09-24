// Credits to randomnerdtutorials.com 
#include <WiFi.h>
#include <WebServer.h>
#include <Keypad.h>
#include <ESP32Servo.h>
#include "pitches.h"
#include "mainHtml.h" //stores the html file

// handle current door states
const int redLedPin = 4;
const int greenLedPin = 16;

const int redButtonPin = 5;
const int blueButtonPin = 17;

const int buzzerPin = 21;

// Servo
const int servoPin = 18;
Servo myservo;
int servoPos = 10;
int closedPos = 110;
int openPos = 10;

// WIFI Settings
//#define USE_INTRANET

// replace this with your homes intranet connect parameters
#define LOCAL_SSID "Elijah's S25 Ultra"
#define LOCAL_PASS "largeocean922"

#define AP_SSID "Silver"
#define AP_PASS "012345678"

char XML[2048];  // the file or data that will be sent (change the 2048 size to somthing appropriate)
char buf[32];  // buffer holder for char operations

IPAddress Actual_IP;

IPAddress PageIP(192,168,1,1);
IPAddress gateway(192,168,1,1);
IPAddress subnet(255,255,255,0);
IPAddress ip;

WebServer server(80); // open in port 80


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
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

byte colPins[ROWS] = {26, 25, 33, 32}; // row pinouts of the keypad R1 = D8, R2 = D7, R3 = D6, R4 = D5
byte rowPins[COLS] = {13, 12, 14, 27};    // column pinouts of the keypad C1 = D4, C2 = D3, C3 = D2
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

char numpadInput[] = "----";

// Button Debounce
int blueButtonState = LOW;
int redButtonState = LOW;
int lastBlueButtonState = LOW;
int lastRedButtonState = LOW;

unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 100;

// General Time
unsigned long currentTime = millis();
unsigned long previousTime = 0;

// Users
// inspired from: https://forum.arduino.cc/t/esp32-webserver-with-user-and-password-authentication/1117484 
const char* userPasswords[]{
  "123A", "456B"
};
bool signedIn = false;
int currentUserIndex;

int isLocked = false;


//Functions
void setup() {
  Serial.begin(115200);
  // Wifi Connection
  #ifdef USE_INTRANET
    WiFi.begin(LOCAL_SSID, LOCAL_PASS);
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }
    Serial.print("IP address: "); Serial.println(WiFi.localIP());
    Actual_IP = WiFi.localIP();
  #endif

  #ifndef USE_INTRANET
    Serial.println("Setting AP (Access Point)…");
    WiFi.softAP(AP_SSID, AP_PASS);
    delay(100);
    WiFi.softAPConfig(PageIP, gateway, subnet);
    delay(100);
    Actual_IP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(Actual_IP);
  #endif
  
  printWifiStatus();

  // Setting Website IP and routes
  server.on("/", sendWebsite); // determines what functions runs when calling the route
  server.on("/xml", sendXML);
  server.on("/BUTTONPRESS", proccesButton);
  server.begin();
  
  // for (int i=0;i<16;i++){ //https://coddy.tech/learn/c/logic_and_flow/using_strcat 
  //   char tempStringContainer[9] = "/BUTTON"
  //   char tempDestinationContainer[15] = 
  //   strcat(tempStringContainer, i);
  //   server.on(tempStringContainer, proccesButton0);
  // }
  // based on this
  
 

  // LED & Button Setups
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(blueButtonPin, INPUT_PULLDOWN);
  pinMode(redButtonPin, INPUT_PULLDOWN);

  myservo.attach(servoPin);
  myservo.write(servoPos);
  pinMode(buzzerPin, OUTPUT);

  handleLEDStates();
  Serial.println("Finished Setup");
}


void loop() {
  char key = keypad.getKey();
  if (key != NO_KEY){
    handleNewCharInput(key);
  }

  if (signedIn){toggleDoorLock();}

  // maintain servo
  myservo.write(servoPos);

  handleLEDStates();
  server.handleClient();
}


void handleNewCharInput(char key){
  if (key == '*'){ // handle cancels/deete/redo
      tone(buzzerPin, 300, 100);
      delay(200);
      clearNumpadInput();
      Serial.println("cleared");

    } else if (key == '#'){ // handle submits
      
      Serial.print("submitted: ");
      Serial.println(numpadInput);

      if (isNumpadInputFull() == false){
        tone(buzzerPin, 300, 100);
        delay(200);
        Serial.println("Input has not reach 4 characters yet");
      } else {
  
        int usersLength = sizeof(userPasswords) / sizeof(userPasswords[0]); // taken from https://www.w3schools.com/cpp/cpp_arrays_size.asp 
        for (int passwordIndex=0; passwordIndex<usersLength; passwordIndex++){
          if (signedIn){break;}
          int correctMatch = 0;

          for (int i=0; i<4; i++){
            if (numpadInput[i] == userPasswords[passwordIndex][i]){
              correctMatch += 1;}
          }
          if (correctMatch == 4){
            Serial.print("Signed IN!!! as user no: ");
            Serial.println(passwordIndex);

            tone(buzzerPin, 1000, 80);
            tone(buzzerPin, 1300, 80);
            tone(buzzerPin, 1500, 80);
            delay(200);
            signedIn = true;
            currentUserIndex = passwordIndex;
            break;
          }
        }
      }
      clearNumpadInput();

    } else { // handle char input
      bool isFull = isNumpadInputFull();

      // handle if numpad is already full
      if (isFull){
        tone(buzzerPin, 300, 100);
        delay(200);
      } else {
        tone(buzzerPin, 120, 100);
        delay(200);
        for (int i=0; i<4; i++){
          if (numpadInput[i] == '-'){
            numpadInput[i] = key;
            break;
          }
        }
        Serial.println(numpadInput);
      }
    }
}


void sendWebsite(){
  // do stuff
  Serial.println("opening '/'");
  // 200 is the timeout time to wait for procces before timeout
  server.send(200, "text/html", PAGE_MAIN); // otherwise replace the empty string with buf containg data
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


void printWifiStatus() {
  #ifdef USE_INTRANET
    // print the SSID of the network you're attached to:
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());

    // print your WiFi shield's IP address:
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

     // print the received signal strength:
    long rssi = WiFi.RSSI();
    Serial.print("signal strength (RSSI):");
    Serial.print(rssi);
    Serial.println(" dBm");
    // print where to go in a browser:
    Serial.print("Open http://");
    Serial.println(ip);
  #endif

  #ifndef USE_INTRANET
    Serial.print("AP SSID: ");
    Serial.println(AP_SSID);

    Serial.print("AP IP Address: ");
    Serial.println(WiFi.softAPIP());
  #endif
}


void sendXML(){
  strcpy(XML, "<?xml version = '1.0'?>\n<Data>\n");
  
  // include all data to be sent here
  sprintf(buf, "<C0>%c</C0>\n", numpadInput[0]);
  strcat(XML, buf);
  sprintf(buf, "<C1>%c</C1>\n", numpadInput[1]);
  strcat(XML, buf);
  sprintf(buf, "<C2>%c</C2>\n", numpadInput[2]);
  strcat(XML, buf);
  sprintf(buf, "<C3>%c</C3>\n", numpadInput[3]);
  strcat(XML, buf);

  // handle door state data
  int isLockedBit;
  if (isLocked){isLockedBit=1;}else{isLockedBit=0;}
  Serial.println(isLockedBit);
  sprintf(buf, "<DS>%d</DS>\n", isLockedBit);
  strcat(XML, buf);

  strcat(XML, "</Data>\n");

  server.send(200, "text/xml", XML);
}


void clearNumpadInput(){
  for (int i=0; i<4; i++){
    numpadInput[i] = '-';
  }
}


bool isNumpadInputFull(){
  // Check if numpad input is full
  bool isFull = false;
  for (int i=0; i<4; i++){
    if (numpadInput[i] == '-'){
      break;
    }
    if (i == 3){
      isFull = true;
    }
  }
  return isFull;
}


void toggleDoorLock(){
  Serial.println("toggling");
  if (servoPos == openPos){
    servoPos=closedPos;
    isLocked = true;
  } else {
    servoPos=openPos;
    isLocked = false;
  }

  signedIn = false;
  currentUserIndex = 0;
}


void handleLEDStates(){
  if (isLocked){
    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);
  } else {
    digitalWrite(redLedPin, LOW);
    digitalWrite(greenLedPin, HIGH);
  }
}


void proccesButton(){
  String inputChar = server.arg("VALUE");
  int x_index = atoi(&inputChar[0]); // https://www.geeksforgeeks.org/cpp/cpp-program-for-char-to-int-conversion/ 
  int y_index = atoi(&inputChar[2]);
  char inputtedChar = keys[x_index][y_index];

  Serial.println(inputtedChar);
  
  handleNewCharInput(inputtedChar);
  //handleNewCharInput(inputChar[0]);
  server.send(200, "text/plain", "OK");
}