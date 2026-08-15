#include <EEPROM.h>

int storedValue = 0;     // Variable to store the value
int address = 0;         // EEPROM address to store the value

void setup() {
  Serial.begin(9600);

  // Read the stored value from EEPROM
  storedValue = EEPROM.read(address);  // Read from EEPROM address 0

  // If the EEPROM is empty (value is 255, which is the default), initialize the variable
  if (storedValue == 255) {
    storedValue = 0;
  }

  // Print the stored value
  Serial.print("Stored value: ");
  Serial.println(storedValue);

  // Increment the value and store it back to EEPROM
  storedValue++;

  // Save the new value to EEPROM
  EEPROM.write(address, storedValue);  // Store the value at address 0

  // Wait a moment to see the output
  delay(1000);
}

void loop() {
  // No code needed in loop for this example
}
