int trigPin = 9;
int echoPin = 10;

long duration;
int distance;

void setup()
{
    Serial.begin(9600);

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}

void loop()
{
    // Send ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Read echo
    duration = pulseIn(echoPin, HIGH);

    // Handle no echo
    if (duration == 0)
    {
        distance = 3000;
    }
    else
    {
        distance = duration * 0.034 / 2;

        // Handle very small invalid distances
        if (distance <= 2)
        {
            distance = 3000;
        }

        // Handle very large noise
        if (distance > 300)
        {
            distance = 3000;
        }
    }

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    delay(200);
}