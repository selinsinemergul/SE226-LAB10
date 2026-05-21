#include <LiquidCrystal.h>

LiquidCrystal lcd(36,37,26,27,28,29);

int segmentPins[7] = {22,28,27,26,25,24,23};
int gndPins[4] = {33,34,35,36};
byte numPatterns[10][7] = {
  {0,0,0,0,0,0,1},
  {1,0,0,1,1,1,1},
  {0,0,1,0,0,1,0},
  {0,0,0,0,1,1,0},
  {1,0,0,1,1,0,0},
  {0,1,0,0,1,0,0},
  {0,1,0,0,0,0,0},
  {0,0,0,1,1,1,1},
  {0,0,0,0,0,0,0},
  {0,0,0,0,1,0,0}
};

int dig[4] = {0,0,0,0};

unsigned long previousMillis = 0;
long interval = 1000;

void setup() {

  for(int i = 0; i < 7; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }

  for(int i = 0; i < 4; i++) {
    pinMode(gndPins[i], OUTPUT);
  }

  lcd.begin(16,2);
  lcd.print("counter: ");
}

void loop() {
  long currentMillis = millis();

  if(currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    incrementCounter();
    updateLCD();
  }

  displayAllDigits();
}

void incrementCounter(){
  dig[0]++;

  for(int i = 0; i < 4; i++) {
    if(dig[i] >= 10){
      dig[i] = 0;
      if(i < 3){
        dig[i+1]++;
      }
    }
  }
}

void updateLCD(){
  lcd.setCursor(0,0);
  lcd.print("counter: ");

  for(int i = 3; i >= 0; i--) {
    lcd.print(dig[i]);
  }

  lcd.print(" ");
}

void displayAllDigits(){

  for(int a = 0; a < 4; a++){
    clearSegments();
    int currentNum = dig[a];

    for(int seg = 0; seg < 7; seg++){
      digitalWrite(segmentPins[seg],numPatterns[currentNum][seg]);
    }

    digitalWrite(gndPins[a], HIGH);
    delay(4);
    digitalWrite(gndPins[a], LOW);
  }
}

void clearSegments(){

  for(int i = 0; i < 7; i++){
    digitalWrite(segmentPins[i], HIGH);
  }
}
