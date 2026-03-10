#include <Servo.h>

// Anzahl der Motoren
const int motorCount = 19;
int speakerPin = 30;  // Pin für den Lautsprecher

// Arrays für Servo-Objekte, Pins und Zielpositionen in Grad
Servo motors[motorCount];
int motorPins[motorCount] = {2, 3, 4, 5, 6, 7, 8, 9, 31, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}; // Definiere die Pins
int motorAngles[motorCount] = {39, 150, 83, 95, 70, 100, 85, 35, 145, 150, 30, 160, 30, 95, 90, 40, 140, 30, 145}; // Startwinkel

bool initialized = false;  // Flag, um zu erkennen, ob die Initialisierung durchgeführt wurde

void setup() {
  pinMode(speakerPin, OUTPUT);
  for (int i = 0; i < 19; i++) {
    motors[i].attach(motorPins[i]);
  }
}

void loop() {
  if (!initialized) {
    for (int i = 0; i < 19; i++) {
      motors[i].write(motorAngles[i]);
      delay(1000);
    }

    // R2-D2 Geräusche
    tone(speakerPin, 1200, 100);
    delay(100);
    tone(speakerPin, 1500, 100);
    delay(100);
    tone(speakerPin, 1700, 200);
    delay(200);
    tone(speakerPin, 1300, 150);
    delay(150);
    tone(speakerPin, 2000, 300);
    delay(300);

    initialized = true;  // Initialisierung nur einmal ausführen
  }

  // Hier könnte weiterer Code stehen, z. B. für wiederkehrende Aufgaben
}
