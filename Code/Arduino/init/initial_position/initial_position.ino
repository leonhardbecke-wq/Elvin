#include <Servo.h>

// Anzahl der Motoren
const int motorCount = 19;
int speakerPin = 30;  // Pin für den Lautsprecher

// Arrays für Servo-Objekte, Pins und Zielpositionen in Grad
Servo motors[motorCount];
int motorPins[motorCount] = {2, 3, 4, 5, 6, 7, 8, 9, 31, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}; // Definiere die Pins
int motorAngles[motorCount] = {39, 150, 83, 95, 70, 100, 85, 35, 145, 150, 30, 160, 30, 95, 90, 40, 140, 30, 145}; // Startwinkel

void setup() {
  delay(3000);
   pinMode(speakerPin, OUTPUT);  // Setze den Lautsprecher-Pin als Ausgang
  // Initialisierung aller Servomotoren
  for (int i = 0; i < 19 ; i++) {
    motors[i].attach(motorPins[i]);  // Motor am entsprechenden Pin anhängen
    motors[i].write(motorAngles[i]);  // Anfangswinkel setzen
    delay(1000);
  }
    // R2-D2 "Beep-Boop" Geräusch-Simulation
  
  // Schnelle Folge von verschiedenen Frequenzen
  tone(speakerPin, 1200, 100);  // 1200 Hz für 100 ms
  delay(100);  // Warte für die Dauer des Tons
  
  tone(speakerPin, 1500, 100);  // 1500 Hz für 100 ms
  delay(100);  // Warte für die Dauer des Tons
  
  tone(speakerPin, 1700, 200);  // 1700 Hz für 200 ms
  delay(200);
  
  tone(speakerPin, 1300, 150);  // 1300 Hz für 150 ms
  delay(150);
  
  tone(speakerPin, 2000, 300);  // 2000 Hz für 300 ms (hoher Pfeifton)
  delay(300);
}

void loop() {

}
