// Pin Definitions
const int pirSensor1Pin = 2; // PIR sensor 1 Signal pin
const int pirSensor2Pin = 3; // PIR sensor 2 Signal pin
const int pirSensor3Pin = 4; // PIR sensor 3 Signal pin
const int pirSensor4Pin = 5; // PIR sensor 4 Signal pin
const int waterSensorPin = A0; // Water sensor pin
const int lightSensorPin = A1; // Light sensor (LDR) pin
const int ledPin = 13;         // LED pin

void setup() {
  Serial.begin(9600);
}

void loop() {
  bool motionDetected = checkMotion();
  bool waterDetected = digitalRead(waterSensorPin) == HIGH;
  int lightLevel = analogRead(lightSensorPin);
  bool isDark = lightLevel < 500; // Adjust threshold based on your environment

  if (motionDetected && isDark) {
    // Motion detected in the dark
    digitalWrite(ledPin, HIGH);
  } else if (waterDetected) {
    // Water detected, light up irrespective of ambient light
    digitalWrite(ledPin, HIGH);
  } else if (!isDark && !motionDetected && !waterDetected) {
    // No motion, no water, and it is not dark, keep LED off
    digitalWrite(ledPin, LOW);
  }

  else if (!motionDetected && isDark) {
    // Base case: no motion, it's dark
    digitalWrite(ledPin, LOW);
  }

  delay(500); // Adjust for debounce or to reduce loop execution frequency
}

bool checkMotion() {
  return (digitalRead(pirSensor1Pin) == HIGH ||
          digitalRead(pirSensor2Pin) == HIGH ||
          digitalRead(pirSensor3Pin) == HIGH ||
          digitalRead(pirSensor4Pin) == HIGH);
}
