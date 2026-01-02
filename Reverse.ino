// LED pins (D2 to D12)
int ledPins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
int totalLeds = 11;

// Switch pin (A0 as digital)
int switchPin = A0;

void setup() {
  // Set all LED pins as OUTPUT
  for (int i = 0; i < totalLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  // Switch with internal pull-up
  pinMode(switchPin, INPUT_PULLUP);
}

void loop() {

  // ---------- Forward: 2 → 12 ----------
  for (int i = 0; i < totalLeds; i++) {

    if (digitalRead(switchPin) == HIGH) {
      resetSequence();
      return;
    }

    digitalWrite(ledPins[i], HIGH);
    delay(250);
    digitalWrite(ledPins[i], LOW);
  }

  // ---------- Reverse: 12 → 2 ----------
  for (int i = totalLeds - 1; i >= 0; i--) {

    if (digitalRead(switchPin) == HIGH) {
      resetSequence();
      return;
    }

    digitalWrite(ledPins[i], HIGH);
    delay(250);
    digitalWrite(ledPins[i], LOW);
  }
}

void resetSequence() {
  turnOffAllLeds();
  delay(200);   // debounce
}

void turnOffAllLeds() {
  for (int i = 0; i < totalLeds; i++) {
    digitalWrite(ledPins[i], LOW);
  }
}
