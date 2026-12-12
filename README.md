const int SENSOR_PIN = A0;     // Sensor / Potentiometer / LDR
const int STATUS_LED_PIN = 8;  // Non-blocking heartbeat LED
const int ACTUATOR_PIN = 9;    // Buzzer / Relay / Alert LED

const unsigned long BLINK_INTERVAL_MS = 200;
const unsigned long SAMPLE_INTERVAL_MS = 500;
const unsigned long ACTIVE_DURATION_MS = 2000;
const int SENSOR_THRESHOLD = 512;

unsigned long lastBlinkTime = 0;
unsigned long lastSampleTime = 0;
unsigned long activeStartTime = 0;

bool ledState = false;
bool actuatorActive = false;

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(ACTUATOR_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ACTUATOR_PIN, LOW);
}

void updateHeartbeatLed(unsigned long now) {
  if (now - lastBlinkTime >= BLINK_INTERVAL_MS) {
    lastBlinkTime = now;
    ledState = !ledState;
    digitalWrite(STATUS_LED_PIN, ledState ? HIGH : LOW);
  }
}

void updateSensorAndTrigger(unsigned long now) {
  if (now - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = now;

    int reading = analogRead(SENSOR_PIN);
    Serial.print("Sensor: ");
    Serial.print(reading);
    Serial.print(" | Actuator Active: ");
    Serial.println(actuatorActive ? "YES" : "NO");

    if (reading >= SENSOR_THRESHOLD) {
      actuatorActive = true;
      activeStartTime = now;
      digitalWrite(ACTUATOR_PIN, HIGH);
    }
  }
}

void updateActuatorTimer(unsigned long now) {
  if (actuatorActive && (now - activeStartTime >= ACTIVE_DURATION_MS)) {
    actuatorActive = false;
    digitalWrite(ACTUATOR_PIN, LOW);
    Serial.println("Actuator timer expired -> OFF");
  }
}

void loop() {
  unsigned long now = millis();

  updateHeartbeatLed(now);
  updateSensorAndTrigger(now);
  updateActuatorTimer(now);
}
