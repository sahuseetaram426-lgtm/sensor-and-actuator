const int TRIG_PIN = 6;
const int ECHO_PIN = 7;
const int LED_PIN = 8;
const int BUZZER_PIN = 9;

const unsigned long READ_INTERVAL_MS = 500; // Sensible interval: 500 ms
const float THRESHOLD_CM = 20.0;

unsigned long lastReadTime = 0;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30 ms timeout
  if (duration == 0) {
    return -1.0; // No valid echo
  }
  return (duration * 0.0343f) / 2.0f;
}

void applyOutput(float distanceCm) {
  if (distanceCm > 0 && distanceCm <= THRESHOLD_CM) {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = currentMillis;

    float distance = readDistanceCm();
    applyOutput(distance);

    if (distance < 0) {
      Serial.println("Sensor read timeout / out of range");
    } else {
      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.print(" cm | Alert: ");
      Serial.println(distance <= THRESHOLD_CM ? "ON" : "OFF");
    }
  }
}
