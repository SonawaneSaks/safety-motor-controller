#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Motor driver pins
#define ENA 9
#define IN1 8
#define IN2 7

// Buttons
#define START_BTN 6
#define EMERGENCY_BTN 13

// Buzzer
#define BUZZER 10

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(START_BTN, INPUT_PULLUP);
  pinMode(EMERGENCY_BTN, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("SYSTEM READY");
  lcd.setCursor(0, 1);
  lcd.print("Motor: OFF");

  motorOff();
}

void loop() {
  // Emergency pressed → motor OFF immediately
  if (digitalRead(EMERGENCY_BTN) == LOW) {
    motorOff();
    lcd.clear();
    lcd.print("SAFETY FAULT!");
    lcd.setCursor(0, 1);
    lcd.print("Motor: OFF");
    tone(BUZZER, 800);
    delay(300);
    noTone(BUZZER);
    return;
  }

  // Start button pressed & safety OK
  if (digitalRead(START_BTN) == LOW) {
    delay(200); // debounce

    if (digitalRead(EMERGENCY_BTN) == HIGH) {
      motorOn();
      lcd.clear();
      lcd.print("SYSTEM SAFE");
      lcd.setCursor(0, 1);
      lcd.print("Motor: ON");
      tone(BUZZER, 1200, 200);
    }

    while (digitalRead(START_BTN) == LOW);
  }
}

void motorOn() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 200);
}

void motorOff() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}  
 
