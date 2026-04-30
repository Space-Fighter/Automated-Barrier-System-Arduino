#include <Servo.h>

// Pin definitions
const int TRIG_PIN = 10;
const int ECHO_PIN = 9;
const int SERVO_PIN = 13;

// Distance threshold (in cm) to trigger gate opening
const int THRESHOLD_DISTANCE = 20;

// Servo angles
const int GATE_CLOSED = 0;
const int GATE_OPEN = 90;

// Timing
const unsigned long GATE_OPEN_DURATION = 3000; // ms to keep gate open
const unsigned long MEASURE_INTERVAL = 100;    // ms between measurements

Servo tollGate;

bool gateOpen = false;
unsigned long gateOpenTime = 0;

long measureDistance() {
  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo duration and convert to cm
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999; // No echo = no obstacle
  return duration * 0.034 / 2;
}

void openGate() {
  tollGate.write(GATE_OPEN);
  gateOpen = true;
  gateOpenTime = millis();
  Serial.println("Gate OPENED");
}

void closeGate() {
  tollGate.write(GATE_CLOSED);
  gateOpen = false;
  Serial.println("Gate CLOSED");
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  tollGate.attach(SERVO_PIN);
  tollGate.write(GATE_CLOSED); // Start with gate closed
  Serial.println("Toll System Ready");
}

void loop() {
  static unsigned long lastMeasure = 0;

  if (millis() - lastMeasure >= MEASURE_INTERVAL) {
    lastMeasure = millis();

    long distance = measureDistance();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Open gate if vehicle detected and gate is currently closed
    if (distance < THRESHOLD_DISTANCE && !gateOpen) {
      openGate();
    }
  }

  // Close gate after duration (non-blocking)
  if (gateOpen && millis() - gateOpenTime >= GATE_OPEN_DURATION) {
    closeGate();
  }
}