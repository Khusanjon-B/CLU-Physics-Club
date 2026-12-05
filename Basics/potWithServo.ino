const int potPin = A0;
const int servoPin = 9;

// DS 25kg 180-degree specs: 500us to 2500us pulse width, 50Hz (20000us period)
const int minPulse = 500;
const int maxPulse = 2500;
const unsigned long framePeriod = 20000; 

int lastTargetPulse = 1500;
const int deadzone = 15; // Microseconds of deadzone (approx. 1.3 degrees)

unsigned long lastFrameTime = 0;

void setup() {
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW);
}

void loop() {
  unsigned long currentMicros = micros();

  // Trigger a new 50Hz frame every 20,000 microseconds
  if (currentMicros - lastFrameTime >= framePeriod) {
    lastFrameTime = currentMicros;

    // 1. Oversample the potentiometer (16x average) to eliminate ADC noise
    long potSum = 0;
    for (int i = 0; i < 16; i++) {
      potSum += analogRead(potPin);
    }
    int avgPot = potSum / 16;

    // 2. Map 10-bit ADC (0-1023) to servo pulse width (500-2500us)
    int targetPulse = map(avgPot, 0, 1023, minPulse, maxPulse);

    // 3. Apply deadzone in microseconds
    if (abs(targetPulse - lastTargetPulse) > deadzone) {
      lastTargetPulse = targetPulse;
    }

    // 4. Generate the exact HIGH pulse manually
    digitalWrite(servoPin, HIGH);
    delayMicroseconds(lastTargetPulse);
    digitalWrite(servoPin, LOW);
  }
}
