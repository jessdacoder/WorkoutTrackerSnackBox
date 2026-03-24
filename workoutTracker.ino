#include <ESP32Servo.h>
#define POTATO 12
#define PUSH_BUTTON 13

Servo myservo;

int dataPin = 15;
int clockPin = 4;
int latchPin = 2;

byte lockedFirst  = 0;
byte lockedSecond = 0;
bool lastButtonState = HIGH;
bool celebrating = false;

int posVal = 0;
int servoPin = 5;

void writeToShiftRegisters(byte first, byte second) {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, first);
  shiftOut(dataPin, clockPin, MSBFIRST, second);
  digitalWrite(latchPin, HIGH);
}

void indexToBytes(int index, byte &first, byte &second) {
  first = 0;
  second = 0;
  if (index < 8) {
    first = (1 << (7 - index));
  } else if (index == 8) {
    second = 0b10000000;
  } else if (index == 9) {
    second = 0b01000000;
  }
}

void celebrationSequence() {
  myservo.write(90);
  for (int repeat = 0; repeat < 50; repeat++) {
    for (int i = 0; i < 10; i++) {
      byte f = 0, s = 0;
      indexToBytes(i, f, s);
      writeToShiftRegisters(f, s);
      delay(60);
      writeToShiftRegisters(0, 0);
      delay(40);
    }
  }
}

void setup() {
  pinMode(dataPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(PUSH_BUTTON, INPUT_PULLUP);

  myservo.setPeriodHertz(50);
  myservo.attach(servoPin, 500, 2500);

  myservo.write(0);  
  delay(1000);
}

void loop() {
  int raw   = analogRead(POTATO);
  int index = map(raw, 0, 4095, 0, 9);

  byte potatoFirst  = 0;
  byte potatoSecond = 0;
  indexToBytes(index, potatoFirst, potatoSecond);

  
  bool buttonState = digitalRead(PUSH_BUTTON);
  if (lastButtonState == HIGH && buttonState == LOW) {
    lockedFirst  |= potatoFirst;
    lockedSecond |= potatoSecond;

    
    if (lockedFirst == 0xFF && (lockedSecond & 0b11000000) == 0b11000000) {
      celebrationSequence();
      lockedFirst  = 0;
      lockedSecond = 0;
      myservo.write(0);  
      delay(1000);
    }
    
  }
  lastButtonState = buttonState;

  
  writeToShiftRegisters(lockedFirst | potatoFirst, lockedSecond | potatoSecond);

  delay(50);
}
