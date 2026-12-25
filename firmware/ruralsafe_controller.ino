#include <Arduino.h>

const String SITE_ID = "NH16-CURVE-04";
const float ADVISORY_SPEED_KMH = 40.0;
const float WARNING_THRESHOLD_KMH = 42.0;
const float MIN_VALID_SPEED = 5.0;
const float MAX_VALID_SPEED = 180.0;

const int RADAR_RX_PIN = 16;
const int RADAR_TX_PIN = 17;
const int BEACON_RELAY_PIN = 25;

enum SystemState { STATE_NORMAL, STATE_OVERSPEED, STATE_FAILSAFE };
SystemState currentState = STATE_NORMAL;
unsigned long lastValidReadTime = 0;
const unsigned long SENSOR_TIMEOUT_MS = 5000;

float speedBuffer[3] = {0.0, 0.0, 0.0};
int bufferIndex = 0;

float getMedianSpeed(float a, float b, float c) {
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

void updateDisplay(String line1, String line2) {
  Serial.println("[LED DISPLAY] " + line1 + " | " + line2);
}

void setAmberBeacon(bool active) {
  digitalWrite(BEACON_RELAY_PIN, (active && ((millis() / 250) % 2 == 0)) ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RADAR_RX_PIN, RADAR_TX_PIN);
  pinMode(BEACON_RELAY_PIN, OUTPUT);
  digitalWrite(BEACON_RELAY_PIN, LOW);
  lastValidReadTime = millis();
  updateDisplay("ADVISORY: " + String((int)ADVISORY_SPEED_KMH) + " KM/H", "DRIVE SAFELY");
}

void loop() {
  if (Serial2.available()) {
    float rawSpeed = Serial2.parseFloat();
    if (rawSpeed >= MIN_VALID_SPEED && rawSpeed <= MAX_VALID_SPEED) {
      lastValidReadTime = millis();
      speedBuffer[bufferIndex] = rawSpeed;
      bufferIndex = (bufferIndex + 1) % 3;
      float filteredSpeed = getMedianSpeed(speedBuffer[0], speedBuffer[1], speedBuffer[2]);
      if (filteredSpeed > WARNING_THRESHOLD_KMH) {
        currentState = STATE_OVERSPEED;
        updateDisplay("YOUR SPEED: " + String((int)filteredSpeed) + " KM/H", "SLOW DOWN - CURVE AHEAD");
      } else {
        currentState = STATE_NORMAL;
        updateDisplay("YOUR SPEED: " + String((int)filteredSpeed) + " KM/H", "SAFE SPEED");
      }
    }
  }
  if (millis() - lastValidReadTime > SENSOR_TIMEOUT_MS && currentState != STATE_FAILSAFE) {
    currentState = STATE_FAILSAFE;
    updateDisplay("CAUTION: SHARP CURVE", "REDUCE SPEED");
  }
  setAmberBeacon(currentState == STATE_OVERSPEED);
  delay(50);
}
