/* LCD + Ultrasonic Sensor + LED Brightness Control */

int distance, time_us, inch;

#include <LiquidCrystal.h>
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);  // RS, E, D4, D5, D6, D7

// LED on PWM pin 5
int ledPin = 5;

void setup() {
  pinMode(7, OUTPUT);  // Trig Pin
  pinMode(6, INPUT);   // Echo Pin
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);
  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("****WELCOME****");
  delay(2000);

  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("DISTANCE");
  lcd.setCursor(0, 1);
  lcd.print("MEASURING DEVICE");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" DEVICE STARTED ");
  delay(2000);

  lcd.clear();
}

void loop() {
  // Trigger ultrasonic pulse
  digitalWrite(7, LOW);
  delayMicroseconds(5);
  digitalWrite(7, HIGH);
  delayMicroseconds(10);
  digitalWrite(7, LOW);

  // Read echo
  time_us = pulseIn(6, HIGH);

  // Convert to distance
  distance = time_us * 0.034 / 2; 

  // Display distance
  lcd.setCursor(0, 1);
  lcd.print("                ");   
  lcd.setCursor(0, 1);
  lcd.print(distance);
  lcd.print(" cm");

  inch = distance * 0.3937;
  lcd.setCursor(0, 0);
  lcd.print("                ");   
  lcd.setCursor(0, 0);
  lcd.print(inch);
  lcd.print(" inch");

  // Map distance to brightness (10–100 cm → bright → dim)
  int brightness = map(distance, 100, 10, 0, 255);

  // Keep within valid range
  brightness = constrain(brightness, 0, 255);

  analogWrite(ledPin, brightness);
  // --------------------------------------

  // Debug print
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(100);
}
