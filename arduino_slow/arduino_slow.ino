#include <Servo.h>

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 13;

const int THRESHOLD_DISTANCE = 20;
const int GATE_CLOSED = 0;
const int GATE_OPEN = 90;

const unsigned long GATE_OPEN_DURATION = 3000;
const unsigned long MEASURE_INTERVAL = 500;

Servo tollGate;
bool gateOpen = false;
unsigned long gateOpenTime = 0;

// ← this was missing
void moveServo(int targetAngle) {
  int current = tollGate.read();
  int step = (targetAngle > current) ? 1 : -1;
  while (current != targetAngle) {
    current += step;
    tollGate.write(current);
    delay(15);
  }
}

long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void openGate() {
  tollGate.attach(SERVO_PIN);
  moveServo(GATE_OPEN);
  delay(500);
  tollGate.detach();
  gateOpen = true;
  gateOpenTime = millis();
  Serial.println("Gate OPENED");
}

void closeGate() {
  tollGate.attach(SERVO_PIN);
  moveServo(GATE_CLOSED);
  delay(500);
  tollGate.detach();
  gateOpen = false;
  Serial.println("Gate CLOSED");
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  tollGate.attach(SERVO_PIN);
  tollGate.write(GATE_CLOSED);
  delay(500);
  tollGate.detach(); // ← detach after startup position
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

    if (distance < THRESHOLD_DISTANCE && !gateOpen) {
      openGate();
    }
  }

  if (gateOpen && millis() - gateOpenTime >= GATE_OPEN_DURATION) {
    closeGate();
  }
}