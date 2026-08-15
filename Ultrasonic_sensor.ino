const int trigPin = 5;
const int echoPin = 6;
long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);  // Set trigPin as OUTPUT
  pinMode(echoPin, INPUT);   // Set echoPin as INPUT
  Serial.begin(115200);        // Start serial communication at 9600 baud
}

void loop() {
  // Clears the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Sends a HIGH pulse to trigPin for 10 microseconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Reads the echoPin, returns the duration of the pulse in microseconds
  duration = pulseIn(echoPin, HIGH);

  // Check if the duration is valid
  if (duration == 0) {
    // No echo received (sensor might be disconnected or malfunctioning)
    Serial.println("Sensor not detected or malfunctioning.");
  } else {
    // Calculate the distance in cm
    distance = duration * 0.034 / 2;

    // Check if the distance is within a valid range (2cm to 400cm for HC-SR04)
    if (distance < 2 || distance > 400) {
      Serial.println("Invalid distance detected. Check sensor connections.");
    } else {
      // Print the valid distance
      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.println(" cm");
    }
  }

  delay(100);  // Delay before the next measurement
}
