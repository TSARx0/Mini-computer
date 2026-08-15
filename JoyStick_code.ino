const int joyStick_SW_pin = 12;
const int joyStick_X_pin = 0;
const int joyStick_Y_pin = 1;

void setup() {
  // put your setup code here, to run once:
  pinMode(joyStick_SW_pin, INPUT);
  digitalWrite(joyStick_SW_pin, HIGH);
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("Switch: ");
  Serial.print(digitalRead(joyStick_SW_pin));
  Serial.print("\n");
  Serial.print("X-axis: ");
  Serial.print(analogRead(joyStick_X_pin));
  Serial.print("\n");
  Serial.print("Y-axis: ");
  Serial.print(analogRead(joyStick_Y_pin));
  Serial.print("\n\n");
  delay(10);
}
