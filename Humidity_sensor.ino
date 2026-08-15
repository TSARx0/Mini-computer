#include <DHT.h>

// Set the pin where the DHT sensor data pin is connected
int humiditySensor_pin = 4;  // Change this to the pin you're using, e.g., pin 2

// Set the sensor type
#define DHT_TYPE DHT11  // You can change this to DHT22 if you're using a DHT22 sensor

// Create an instance of the DHT sensor
DHT dht(humiditySensor_pin, DHT_TYPE);

void setup() {
  // Start the serial communication
  Serial.begin(115200);
  
  // Initialize the sensor
  dht.begin();
}

void loop() {
  // Wait a few seconds between readings
  delay(2000);  // Wait 2 seconds

  // Read humidity and temperature
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();  // For Celsius
  // If you want Fahrenheit, use: dht.readTemperature(true);

  // Check if readings are valid
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Print the results to the Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print("%  ");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println("°C");
}
