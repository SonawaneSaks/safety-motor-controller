# Safety-Interlocked Motor Controller

![Platform](https://img.shields.io/badge/platform-Tinkercad-blue)
![Language](https://img.shields.io/badge/language-Embedded%20C-green)
![MCU](https://img.shields.io/badge/MCU-ATmega328P-red)

## 📌 Overview

This project demonstrates a **Safety-Interlocked Motor Controller** using ATmega328P microcontroller. The system ensures motor operates only under safe conditions and **immediately stops when emergency stop button is pressed**. Visual (LCD) and audible (buzzer) indicators alert users during fault conditions.

## 🎯 Objectives

- Design motor control system with safety interlock protection
- Interface ATmega328P with DC motor using motor driver
- Implement Emergency Stop (E-STOP) mechanism
- Display system status on 16×2 LCD
- Simulate industrial safety logic using embedded systems

## 🧠 Working Principle

The ATmega328P continuously monitors the emergency stop button. During normal operation, the motor runs and LCD displays status. When emergency button is pressed, the controller immediately disables the motor driver outputs, stops the motor, activates buzzer, and displays safety fault message.

## 📋 Components (Simulated in Tinkercad)

| Component | Description |
|-----------|-------------|
| ATmega328P | Microcontroller |
| DC Motor | Motor load (simulated) |
| L293D | Motor driver IC |
| Push Button | Emergency stop switch |
| Push Button | Start button |
| LCD 16×2 | System status display |
| Buzzer | Audible fault indication |
| Power Supply | Virtual 5V / 9V supply |

## 🔌 Pin Connections

| Component | Pin(s) |
|-----------|--------|
| LCD RS | 12 |
| LCD E | 11 |
| LCD D4-D7 | 5, 4, 3, 2 |
| ENA (Motor Enable) | 9 |
| IN1 | 8 |
| IN2 | 7 |
| Start Button | 6 |
| Emergency Button | 13 |
| Buzzer | 10 |

## 💻 Code Example

```c
// Emergency stop logic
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
