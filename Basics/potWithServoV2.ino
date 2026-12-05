const int potPin = A0;
const int servoPin = 8;

// DS3225MG specs: 500us (0 deg) to 2500us (180 deg), 50Hz (20,000us period)
const int minPulse = 500;
const int maxPulse = 2500;
const unsigned long framePeriod = 20000;

float smoothedPot = 0;
int lastSentPulse = 1500;
const int deadzone = 12; // Microseconds (must exceed DS3225MG's 3us internal deadband)

unsigned long lastFrameTime = 0;

void setup() {
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW);
  
  // Initialize filter to current pot position so servo doesn't slam on boot
  smoothedPot = analogRead(potPin);
}

void loop() {
  unsigned long currentMicros = micros();

  if (currentMicros - lastFrameTime >= framePeriod) {
    lastFrameTime = currentMicros;

    // 1. Oversample (16 reads) + Exponential Moving Average to kill ADC noise
    long rawSum = 0;
    for (int i = 0; i < 16; i++) {
      rawSum += analogRead(potPin);
    }
    float avgPot = rawSum / 16.0;
    smoothedPot = (0.2 * avgPot) + (0.8 * smoothedPot);

    // 2. Map smoothed reading to 500-2500us
    int targetPulse = map((int)smoothedPot, 0, 1023, minPulse, maxPulse);

    // 3. Apply hysteresis deadzone
    if (abs(targetPulse - lastSentPulse) >= deadzone) {
      lastSentPulse = targetPulse;
    }

    // 4. Generate rock-solid pulse with interrupts disabled so timer ticks don't stretch it
    noInterrupts();
    digitalWrite(servoPin, HIGH);
    delayMicroseconds(lastSentPulse);
    digitalWrite(servoPin, LOW);
    interrupts();
  }
}
