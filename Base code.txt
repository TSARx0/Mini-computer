#include <Adafruit_GFX.h> 
#include <Adafruit_ST7735.h> 
#include <Adafruit_ST7789.h> 
#include <SPI.h>
#include <EEPROM.h>
#include <DHT.h>

#if defined(ARDUINO_FEATHER_ESP32) 
  #define TFT_CS         14
  #define TFT_RST        15
  #define TFT_DC         32

#elif defined(ESP8266)
  #define TFT_CS         4
  #define TFT_RST        16                                            
  #define TFT_DC         5

#else
  #define TFT_CS        10
  #define TFT_RST        9 
  #define TFT_DC         8
#endif

#define DHT_TYPE DHT11  // Change this to DHT22 if you're using a DHT22 sensor

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Arduino Uno Pins
int arduinoUno_pin[] = {0, 1, 4, 5, 6, 7};

// For JoyStick
const int joyStick_SW_pin = 12;
const int joyStick_X_pin  = 0;
const int joyStick_Y_pin  = 1;

// For Ultrasonic Sensor
int ultrasonicSensor_trigPin = 5;
int ultrasonicSensor_echoPin = 6;

// For Humidity Sensor
int humiditySensor_pin = 4;
DHT dht(humiditySensor_pin, DHT_TYPE);


/* Variables */
bool systemMenu_A01_joyStick_Y_tick     = false;
bool systemMenu_A0102_joyStick_Y_tick   = false;
bool systemMenu_A010202_joyStick_Y_tick = false;
bool systemMenu_A010203_joyStick_Y_tick = false;

bool ultrasonicSensor_pin_find = false;
bool humiditySensor_pin_find   = false;

bool ultrasonicSensor_display_update_require = true;
bool humiditySensor_display_update_require   = true;


int joyStick_pre_X = analogRead(joyStick_X_pin);
int joyStick_pre_Y = analogRead(joyStick_Y_pin);

int systemMenu_A01_select     = 2;
int systemMenu_A0102_select   = 2;

int systemMenu_A010202_state = 0;
int systemMenu_A010203_state = 0;

int ultrasoniSensor_pre_distance_unit = 0;
int ultrasoniSensor_distance_unit     = 0; /* 0=cm, 1=metre, 2=foot, 3=inch */

int humiditySensor_pre_temperature_unit = 0;
int humiditySensor_temperature_unit     = 0; /* 0=celsius, 1=fahrenheit, 2=kelvin */


float ultrasonicSensor_distance_in_cm = 0.0;
float ultrasonicSensor_pre_distance   = -1.0;
float ultrasonicSensor_distance       = 0.0;

float humiditySensor_temperature_in_celsius = 0.0;
float humiditySensor_pre_temperature        = -1.0;
float humiditySensor_temperature            = 0.0;
float humiditySensor_pre_humidity           = -1.0;
float humiditySensor_humidity               = 0.0;


/*
A01 <- Main menu  
A0102 <- Sensor menu
A010202 <- Ultrasonic sensor
A010203 <- Humidity sensor
*/
String systemMenu = "A010203";

String ultrasonicSensor_distance_str = "";
int lengthString_ultrasonicSensor_distance_str = -1;

String humiditySensor_temperature_str = "";
int lengthString_humiditySensor_temperature_str = -1;
String humiditySensor_humidity_str = "";
int lengthString_humiditySensor_humidity_str = -1;


float measureUnitvalueRelativeToCm[] = {1.0, 0.01, 0.0328084, 0.3937008};

float temperatureUnitvalueRelativeToCelsius[]      = {1.0, 1.8, 1.0};
float temperatureUnitAddedvalueRelativeToCelsius[] = {0.0, 32.0, 273.15};

String measureUnit[] = {"cm", "metre", "foot", "inch"};
int lengthArray_measureUnit = (int)(sizeof(measureUnit) / sizeof(measureUnit[0]));
int lengthStringEach_measureUnit = -1;

String temperatureUnit[] = {"celsius", "fahrenheit", "kelvin"};
int lengthArray_temperatureUnit = (int)(sizeof(temperatureUnit) / sizeof(temperatureUnit[0]));
int lengthStringEach_temperatureUnit = -1;


float p = 3.1415926;


/* Main Proram Setup */
void setup(void) {
  Serial.begin(9600);

  tft.initR(INITR_BLACKTAB);

  uint16_t time = millis();
  tft.fillScreen(ST77XX_BLACK);
  time = millis() - time;

  // For JoyStick
  pinMode(joyStick_SW_pin, INPUT);
  digitalWrite(joyStick_SW_pin, HIGH);

  // For Humidity Sensor
  dht.begin();
  
  Serial.begin(115200);

  // Print initial window
  drawWindow();
}


/* Main Proram Loop */
void loop() {
  joyStick();
  
  if (systemMenu == "A01")
  {
    if (digitalRead(joyStick_SW_pin) == 0) {
      if (systemMenu_A01_select == 1) {
        systemMenu = "A0101";
      }
      else if (systemMenu_A01_select == 2) {
        systemMenu = "A0102";
      }
      else if (systemMenu_A01_select == 3) {
        systemMenu = "A0103";
      }
      else if (systemMenu_A01_select == 4) {
        systemMenu = "A0104";
      }

      drawWindow();
      delay(100);
    }
    else if (digitalRead(joyStick_SW_pin) == 1)
    {
      if (joyStick_pre_Y < 210) {
        systemMenu_A01_select += 1;

        systemMenu_A01_joyStick_Y_tick = true;
      } 
      else if (800 < joyStick_pre_Y) {
        systemMenu_A01_select -= 1;

        systemMenu_A01_joyStick_Y_tick = true;
      }


      if (systemMenu_A01_joyStick_Y_tick == true) {
        systemMenu_A01_joyStick_Y_tick = false;

        drawWindow();
        delay(100);
      } 
      else {
        delay(15);
      }
    }
  }

  else if (systemMenu == "A0102")
  {
    if (digitalRead(joyStick_SW_pin) == 0) {
      if (systemMenu_A0102_select == 1) {
        systemMenu = "A010201";
      }
      else if (systemMenu_A0102_select == 2) {
        systemMenu = "A010202";
        ultrasonicSensor_display_update_require = true;
      }
      else if (systemMenu_A0102_select == 3) {
        systemMenu = "A010203";
        humiditySensor_display_update_require = true;
      }

      drawWindow();
      delay(100);
    }
    else if (digitalRead(joyStick_SW_pin) == 1)
    {
      if (((joyStick_pre_X < 210) || (800 < joyStick_pre_X)) && !((joyStick_pre_Y < 210) || (800 < joyStick_pre_Y))) {
        systemMenu = "A01";
        drawWindow();
        delay(100);
      }
      else
      {
        if (joyStick_pre_Y < 210) {
          systemMenu_A0102_select += 1;

          systemMenu_A0102_joyStick_Y_tick = true;
        } 
        else if (800 < joyStick_pre_Y) {
          systemMenu_A0102_select -= 1;

          systemMenu_A0102_joyStick_Y_tick = true;
        }


        if (systemMenu_A0102_joyStick_Y_tick == true) {
          systemMenu_A0102_joyStick_Y_tick = false;

          drawWindow();
          delay(100);
        } 
        else {
          delay(15);
        }
      }
    }
  }

  /* Ultrasonic Sensor */
  else if (systemMenu == "A010202") {
    if (((joyStick_pre_X < 210) || (800 < joyStick_pre_X)) && !((joyStick_pre_Y < 210) || (800 < joyStick_pre_Y))) {
      systemMenu = "A0102";
      systemMenu_A010202_state = 0;
        
      drawWindow();
      delay(100);
    }
    else
    {
      if (ultrasonicSensor_pin_find == false)
      {
        // Ultrasonic Sensor auto pin detect code
        /*
        for (int i=0; i<(sizeof(arduinoUno_pin)/sizeof(arduinoUno_pin[0])); i++) {
          for (int j=0; j<(sizeof(arduinoUno_pin)/sizeof(arduinoUno_pin[0])); j++) {
            if (i == j)
            {
              // pass
            }
            else
            {
              ultrasonicSensor_trigPin = arduinoUno_pin[i];
              ultrasonicSensor_echoPin = arduinoUno_pin[j];

              pinMode(ultrasonicSensor_trigPin, OUTPUT);
              pinMode(ultrasonicSensor_echoPin, INPUT); 

              ultrasonicSensor_pin_detect();

              if (ultrasonicSensor_pin_find == true) {
                break;
              }
            }//

            if (((joyStick_pre_X < 210) || (800 < joyStick_pre_X)) && !((joyStick_pre_Y < 210) || (800 < joyStick_pre_Y))) {
              systemMenu = "A0102";
              systemMenu_A010202_state = 0;
        
              drawWindow();
              delay(100);

              break;
            }
          }

          if ((ultrasonicSensor_pin_find == true) || (systemMenu != "A010202")) {
            break;
          }
        }
        */

        pinMode(ultrasonicSensor_trigPin, OUTPUT);
        pinMode(ultrasonicSensor_echoPin, INPUT); 

        ultrasonicSensor_pin_detect();
      }
      else
      {
        ultrasonicSensor_pin_detect();
      }

      if (systemMenu == "A010202")
      {
          if (joyStick_pre_Y < 210) {
          ultrasoniSensor_distance_unit += 1;

          systemMenu_A010202_joyStick_Y_tick = true;
        } 
        else if (800 < joyStick_pre_Y) {
          ultrasoniSensor_distance_unit -= 1;

          systemMenu_A010202_joyStick_Y_tick = true;
        }

        if (systemMenu_A010202_joyStick_Y_tick == true) {
          systemMenu_A010202_joyStick_Y_tick = false;

          ultrasonicSensor_display_update_require = true;

          drawWindow();
          delay(100);
        } 
        else {
          drawWindow();
          delay(15);
        }
      }
      else
      {
        // pass
      }
    }
  }

  /* Humidity Sensor */
  else if (systemMenu == "A010203")
  {
    if (((joyStick_pre_X < 210) || (800 < joyStick_pre_X)) && !((joyStick_pre_Y < 210) || (800 < joyStick_pre_Y))) {
      systemMenu = "A0102";
      systemMenu_A010203_state = 0;
      humiditySensor_pin_find = false;
        
      drawWindow();
      delay(100);
    }
    else
    {
      if (humiditySensor_pin_find == false)
      {
        /* Develop: Write code to autodetect humidity sensor's pin */
        
        DHT dht(humiditySensor_pin, DHT_TYPE);
        dht.begin();

        humiditySensor_pin_detect();
      }
      else
      {
        humiditySensor_pin_detect();
      }

      if (systemMenu == "A010203")
      {
        if (joyStick_pre_Y < 210) {
          humiditySensor_temperature_unit += 1;

          systemMenu_A010203_joyStick_Y_tick = true;
        } 
        else if (800 < joyStick_pre_Y) {
          humiditySensor_temperature_unit -= 1;

          systemMenu_A010203_joyStick_Y_tick = true;
        }

        if (systemMenu_A010203_joyStick_Y_tick == true) {
          systemMenu_A010203_joyStick_Y_tick = false;

          humiditySensor_display_update_require = true;

          drawWindow();
          delay(100);
        } 
        else {
          drawWindow();
          delay(15);
        }
      }
      else
      {
        // pass
      }
    }
  }
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Functions////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void humiditySensor_pin_detect() {
  // Read humidity and temperature
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();  // For Celsius

  // Check if readings are valid
  if (isnan(humidity) || isnan(temperature))
  {
    if (systemMenu_A010203_state != -1) {
      humiditySensor_display_update_require = true;
    }
    
    systemMenu_A010203_state = -1;

    // Debug
    //Serial.println("Failed to read from DHT sensor");
    
    return;
  }
  else
  {
    systemMenu_A010203_state = 1;

    humiditySensor_temperature_in_celsius = temperature;

    humiditySensor_temperature = ( (humiditySensor_temperature_in_celsius + temperatureUnitAddedvalueRelativeToCelsius[humiditySensor_temperature_unit]) * temperatureUnitvalueRelativeToCelsius[humiditySensor_temperature_unit]);

    humiditySensor_humidity = humidity;

    if ((humiditySensor_pre_temperature != humiditySensor_temperature) || (humiditySensor_pre_humidity != humiditySensor_humidity)) {
      humiditySensor_display_update_require = true;

      humiditySensor_pre_temperature = humiditySensor_temperature;
      humiditySensor_pre_humidity = humiditySensor_humidity;
    } else {
      humiditySensor_display_update_require = false;
    }

    // Debug
    /*
    Serial.print("\n\nHumiditySensor: \n");
    Serial.print("  Temperature: ");
    Serial.print(humiditySensor_temperature);
    Serial.print(temperatureUnit[humiditySensor_temperature_unit]);
    Serial.print("\n");
    Serial.print("  Humidity: ");
    Serial.print(humiditySensor_humidity);
    Serial.print("%");
    */
  }
}

void ultrasonicSensor_pin_detect() {
  // Clears the trigPin
  digitalWrite(ultrasonicSensor_trigPin, LOW);
  delayMicroseconds(2);

  // Sends a HIGH pulse to trigPin for 10 microseconds
  digitalWrite(ultrasonicSensor_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(ultrasonicSensor_trigPin, LOW);

  // Reads the echoPin, returns the duration of the pulse in microseconds
  float duration = pulseIn(ultrasonicSensor_echoPin, HIGH);

  // Check if the duration is valid
  if (duration == 0) {
    // No echo received (sensor might be disconnected or malfunctioning)
    if (systemMenu_A010202_state != -1) {
      ultrasonicSensor_display_update_require = true;
    }
    
    ultrasonicSensor_pin_find = false;
    systemMenu_A010202_state = -1;

    // Debug
    //Serial.println("Sensor not detected or malfunctioning.");
  } else {
    // Calculate the distance in cm
    float distance = (duration * 0.034 / 2);

    // Check if the distance is within a valid range (2cm to 400cm for HC-SR04)
    if (distance < 2/* || distance > 400 */) {
      if (systemMenu_A010202_state != -2) {
        ultrasonicSensor_display_update_require = true;
      }
      
      ultrasonicSensor_pin_find = false;
      systemMenu_A010202_state = -2;

      // Debug
      //Serial.println("Invalid distance detected. Check sensor connections.");
    } else {
      ultrasonicSensor_pin_find = true;
      systemMenu_A010202_state = 1;

      ultrasonicSensor_distance_in_cm = distance;

      ultrasonicSensor_distance = (ultrasonicSensor_distance_in_cm * measureUnitvalueRelativeToCm[ultrasoniSensor_distance_unit]);

      if (ultrasonicSensor_pre_distance != ultrasonicSensor_distance) {
        ultrasonicSensor_display_update_require = true;

        ultrasonicSensor_pre_distance = ultrasonicSensor_distance;
      } else {
        ultrasonicSensor_display_update_require = false;
      }

      // Debug
      /*
      Serial.print("\n\nUltrasonicSensor:\n");
      Serial.print("  Distance: ");
      Serial.print(ultrasonicSensor_distance);
      Serial.print(" ");
      Serial.print(measureUnit[ultrasoniSensor_distance_unit]);
      */
    }
  }
}

void testdrawtext(char *text, uint16_t color) {
  tft.setCursor(0, 0);
  tft.setTextColor(color);
  tft.setTextWrap(true);
  tft.print(text);
}

void joyStick() {
  int xx = analogRead(joyStick_X_pin);
  int yy = analogRead(joyStick_Y_pin);
  
  if (xx != joyStick_pre_X || yy != joyStick_pre_Y) {
    // Debug
    /*
    Serial.print("JoyStick:");
    Serial.print("\n");
    Serial.print("  JoyStick Switch: ");
    Serial.print(digitalRead(joyStick_SW_pin));
    Serial.print("\n");
    Serial.print("  JoyStick X-axis: ");
    Serial.print(analogRead(xx));
    Serial.print("\n");
    Serial.print("  JoyStick Y-axis: ");
    Serial.print(analogRead(yy));
    Serial.print("\n\n");
    */
    
    
    joyStick_pre_X = xx;
    joyStick_pre_Y = yy;
  }
}

void drawWindow() {
  if (systemMenu == "A01") {
    systemMenu_A01();
  }
  else if (systemMenu == "A0102") {
    systemMenu_A0102();
  }
  else if (systemMenu == "A010202") {
    systemMenu_A010202();
  }
  else if (systemMenu == "A010203") {
    systemMenu_A010203();
  }
  else {
    tft.fillRect(0, 0, tft.width(), tft.height(), tft.color565(255, 0, 0));
    tft.setCursor(5, 75);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(1);
    tft.print("Error drawing window");
  }
}

void systemMenu_A01() {
  if (4 < systemMenu_A01_select) {
    systemMenu_A01_select = 1;
  } else if (systemMenu_A01_select < 1) {
    systemMenu_A01_select = 4;
  }
  
  if (systemMenu_A01_select == 1)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);

    tft.fillRect(4, 60, 120, 32, tft.color565(255, 0, 0));
    tft.drawRect(4, 60, 120, 32, tft.color565(255, 255, 255));
    tft.setCursor(50, 66);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(3);
    tft.print("AI");

    tft.fillRect(15, 95, 98, 24, tft.color565(40, 40, 40));
    tft.drawRect(15, 95, 98, 24, tft.color565(40, 40, 40));
    tft.setCursor(29, 100);
    tft.setTextColor(tft.color565(204, 204, 204));
    tft.setTextSize(2);
    tft.print("Sensor");

    tft.fillRect(31, 122, 66, 15, tft.color565(30, 30, 30));
    tft.drawRect(31, 122, 66, 15, tft.color565(30, 30, 30));
    tft.setCursor(47, 126);
    tft.setTextColor(tft.color565(150, 150, 150));
    tft.setTextSize(1);
    tft.print("Option");

    tft.fillRect(50, 140, 28, 7, tft.color565(20, 20, 20));
    tft.drawRect(50, 140, 28, 7, tft.color565(20, 20, 20));
  }
  
  else if (systemMenu_A01_select == 2)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);

    tft.fillRect(15, 33, 98, 24, tft.color565(40, 40, 40));
    tft.drawRect(15, 33, 98, 24, tft.color565(40, 40, 40));
    tft.setCursor(53, 38);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("AI");

    tft.fillRect(4, 60, 120, 32, tft.color565(255, 0, 0));
    tft.drawRect(4, 60, 120, 32, tft.color565(255, 255, 255));
    tft.setCursor(12, 66);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(3);
    tft.print("Sensor");

    tft.fillRect(15, 95, 98, 24, tft.color565(40, 40, 40));
    tft.drawRect(15, 95, 98, 24, tft.color565(40, 40, 40));
    tft.setCursor(29, 100);
    tft.setTextColor(tft.color565(204, 204, 204));
    tft.setTextSize(2);
    tft.print("Option");

    tft.fillRect(31, 122, 66, 15, tft.color565(30, 30, 30));
    tft.drawRect(31, 122, 66, 15, tft.color565(30, 30, 30));
    tft.setCursor(47, 126);
    tft.setTextColor(tft.color565(150, 150, 150));
    tft.setTextSize(1);
    tft.print("Credit");
  }
  
  else if (systemMenu_A01_select == 3)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);
    
    tft.fillRect(50, 23, 28, 7, tft.color565(20, 20, 20));
    tft.drawRect(50, 23, 28, 7, tft.color565(20, 20, 20));

    tft.fillRect(31, 15, 66, 15, tft.color565(30, 30, 30));
    tft.drawRect(31, 15, 66, 15, tft.color565(30, 30, 30));
    tft.setCursor(58, 19);
    tft.setTextColor(tft.color565(150, 150, 150));
    tft.setTextSize(1);
    tft.print("AI");

    tft.fillRect(15, 33, 98, 24, tft.color565(40, 40, 40));
    tft.drawRect(15, 33, 98, 24, tft.color565(40, 40, 40));
    tft.setCursor(30, 38);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("Sensor");

    tft.fillRect(4, 60, 120, 32, tft.color565(255, 0, 0));
    tft.drawRect(4, 60, 120, 32, tft.color565(255, 255, 255));
    tft.setCursor(12, 66);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(3);
    tft.print("Option");

    tft.fillRect(15, 95, 98, 24, tft.color565(40, 40, 40));
    tft.drawRect(15, 95, 98, 24, tft.color565(40, 40, 40));
    tft.setCursor(29, 100);
    tft.setTextColor(tft.color565(204, 204, 204));
    tft.setTextSize(2);
    tft.print("Credit");
  }

  else if (systemMenu_A01_select == 4)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);
    
    tft.fillRect(50, 5, 28, 7, tft.color565(20, 20, 20));
    tft.drawRect(50, 5, 28, 7, tft.color565(20, 20, 20));

    tft.fillRect(31, 15, 66, 15, tft.color565(30, 30, 30));
    tft.drawRect(31, 15, 66, 15, tft.color565(30, 30, 30));
    tft.setCursor(47, 19);
    tft.setTextColor(tft.color565(150, 150, 150));
    tft.setTextSize(1);
    tft.print("Sensor");

    tft.fillRect(15, 33, 98, 24, tft.color565(40, 40, 40));
    tft.drawRect(15, 33, 98, 24, tft.color565(40, 40, 40));
    tft.setCursor(28, 38);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("Option");

    tft.fillRect(4, 60, 120, 32, tft.color565(255, 0, 0));
    tft.drawRect(4, 60, 120, 32, tft.color565(255, 255, 255));
    tft.setCursor(12, 66);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(3);
    tft.print("Credit");
  }
}

void systemMenu_A0102() {
  if (3 < systemMenu_A0102_select) {
    systemMenu_A0102_select = 1;
  } else if (systemMenu_A0102_select < 1) {
    systemMenu_A0102_select = 3;
  }

  if (systemMenu_A0102_select == 1)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);

    tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
    tft.setCursor(44, 4);
    tft.setTextColor(tft.color565(0, 0, 0));
    tft.setTextSize(1);
    tft.print("Go back");
    tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
    tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));
    
    tft.fillRect(2, 74, 126, 34, tft.color565(0, 26, 51));
    tft.drawRect(2, 74, 127, 34, tft.color565(0, 66, 128));
    tft.setCursor(6, 80);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(2);
    tft.print("Water");
    tft.setCursor(6, 97);
    tft.setTextSize(1);
    tft.print("Sensor");

    tft.fillRect(3, 111, 126, 26, tft.color565(40, 40, 40));
    tft.setCursor(6, 117);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("Ultrasonic");

    tft.fillRect(15, 139, 126, 10, tft.color565(20, 20, 20));
  }
  else if (systemMenu_A0102_select == 2)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);

    tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
    tft.setCursor(44, 4);
    tft.setTextColor(tft.color565(0, 0, 0));
    tft.setTextSize(1);
    tft.print("Go back");
    tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
    tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

    tft.fillRect(3, 45, 126, 26, tft.color565(40, 40, 40));
    tft.setCursor(6, 51);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("Water");
    
    tft.fillRect(2, 74, 126, 34, tft.color565(0, 26, 51));
    tft.drawRect(2, 74, 127, 34, tft.color565(0, 66, 128));
    tft.setCursor(6, 80);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(2);
    tft.print("Ultrasonic");
    tft.setCursor(6, 97);
    tft.setTextSize(1);
    tft.print("Sensor");

    tft.fillRect(3, 111, 126, 26, tft.color565(40, 40, 40));
    tft.setCursor(6, 117);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("Humidity");
  }
  else if (systemMenu_A0102_select == 3)
  {
    tft.setTextWrap(false);
    tft.fillScreen(ST77XX_BLACK);

    tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
    tft.setCursor(44, 4);
    tft.setTextColor(tft.color565(0, 0, 0));
    tft.setTextSize(1);
    tft.print("Go back");
    tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
    tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

    tft.fillRect(15, 33, 126, 10, tft.color565(20, 20, 20));

    tft.fillRect(3, 45, 126, 26, tft.color565(40, 40, 40));
    tft.setCursor(6, 51);
    tft.setTextColor(tft.color565(220, 220, 220));
    tft.setTextSize(2);
    tft.print("Ultrasonic");
    
    tft.fillRect(2, 74, 126, 34, tft.color565(0, 26, 51));
    tft.drawRect(2, 74, 127, 34, tft.color565(0, 66, 128));
    tft.setCursor(6, 80);
    tft.setTextColor(tft.color565(255, 255, 255));
    tft.setTextSize(2);
    tft.print("Humidity");
    tft.setCursor(6, 97);
    tft.setTextSize(1);
    tft.print("Sensor");
  }
}

void systemMenu_A010202() {
  if (ultrasonicSensor_display_update_require == true)
  {
    if (systemMenu_A010202_state == -2)
    {
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(255, 0, 0));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(2);
      tft.setCursor(38, 55);
      tft.print("Error");
      tft.setTextSize(1);
      tft.setCursor(17, 75);
      tft.print("Invalid distance");
      tft.setCursor(28, 87);
      tft.print("Check sensor");
      tft.setCursor(30, 99);
      tft.print("connections");
    }
    else if (systemMenu_A010202_state == -1)
    {
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(255, 0, 0));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(2);
      tft.setCursor(38, 60);
      tft.print("Error");
      tft.setTextSize(1);
      tft.setCursor(8, 80);
      tft.print("Sensor not detected");
      tft.setCursor(13, 92);
      tft.print("or malfunctioning");

    }
    else if (systemMenu_A010202_state == 0)
    {
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(0, 0, 0));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(1);
      tft.setCursor(25, 75);
      tft.print("Please wait...");
    }
    else if (systemMenu_A010202_state == 1)
    {
      if (ultrasoniSensor_pre_distance_unit != ultrasoniSensor_distance_unit)
      {
        if (ultrasoniSensor_distance_unit < 0) {
          ultrasoniSensor_distance_unit = lengthArray_measureUnit-1;
        }
        else if (lengthArray_measureUnit-1 < ultrasoniSensor_distance_unit) {
          ultrasoniSensor_distance_unit = 0;
        }

        ultrasonicSensor_distance = (ultrasonicSensor_distance_in_cm * measureUnitvalueRelativeToCm[ultrasoniSensor_distance_unit]);

        ultrasoniSensor_pre_distance_unit = ultrasoniSensor_distance_unit;
      }

      ultrasonicSensor_distance_str = String(ultrasonicSensor_distance , 2);
      lengthString_ultrasonicSensor_distance_str = ultrasonicSensor_distance_str.length();

      lengthStringEach_measureUnit = (measureUnit[ultrasoniSensor_distance_unit]).length();
      
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(0, 0, 26));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.fillTriangle(64, 43, 56, 51, 72, 51, tft.color565(15, 15, 15));
      tft.drawTriangle(64, 43, 56, 51, 72, 51, tft.color565(255, 255, 255));
      tft.fillTriangle(64, 129, 56, 121, 72, 121, tft.color565(15, 15, 15));
      tft.drawTriangle(64, 129, 56, 121, 72, 121, tft.color565(255, 255, 255));

      tft.setCursor(16, 150);
      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(1);
      tft.print("Ultrasonic sensor");

      tft.fillRect(3, 55, 122, 62, tft.color565(0, 26, 77));
      tft.drawRect(3, 55, 122, 62, tft.color565(255, 255, 255));

      if (lengthString_ultrasonicSensor_distance_str == 3) {
        tft.setCursor(47, 69);
      }
      else if (lengthString_ultrasonicSensor_distance_str == 4) {
        tft.setCursor(42, 69);
      }
      else if (lengthString_ultrasonicSensor_distance_str == 5) {
        tft.setCursor(37, 69);
      }
      else if (lengthString_ultrasonicSensor_distance_str == 6) {
        tft.setCursor(32, 69);
      }
      else if (lengthString_ultrasonicSensor_distance_str == 7) {
        tft.setCursor(22, 69);
      }
      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(2);
      tft.print(ultrasonicSensor_distance_str);

      if (lengthStringEach_measureUnit == 2) {
        tft.setCursor(52, 90);
      }
      else if (lengthStringEach_measureUnit == 3) {
        tft.setCursor(47, 90);
      }
      else if (lengthStringEach_measureUnit == 4) {
        tft.setCursor(42, 90);
      }
      else if (lengthStringEach_measureUnit == 5) {
        tft.setCursor(37, 90);
      }
      else if (lengthStringEach_measureUnit == 6) {
        tft.setCursor(32, 90);
      }
      tft.setTextColor(tft.color565(120, 120, 120));
      tft.setTextSize(2);
      tft.print(measureUnit[ultrasoniSensor_distance_unit]);
    }

    ultrasonicSensor_display_update_require = false;
  }
  else if (ultrasonicSensor_display_update_require == false)
  {
    // pass
  }
}

void systemMenu_A010203() {
  if (humiditySensor_display_update_require == true)
  {
    if (systemMenu_A010203_state == -1)
    {
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(255, 0, 0));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(2);
      tft.setCursor(38, 60);
      tft.print("Error");
      tft.setTextSize(1);
      tft.setCursor(23, 80);
      tft.print("Failed to read");
      tft.setCursor(20, 92);
      tft.print("from DHT sensor");
    }
    else if (systemMenu_A010203_state == 0)
    {
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(0, 0, 0));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(1);
      tft.setCursor(25, 75);
      tft.print("Please wait...");
    }
    else if (systemMenu_A010203_state == 1)
    {
      if (humiditySensor_pre_temperature_unit != humiditySensor_temperature_unit)
      {
        if (humiditySensor_temperature_unit < 0) {
          humiditySensor_temperature_unit = lengthArray_temperatureUnit-1;
        }
        else if (lengthArray_temperatureUnit-1 < humiditySensor_temperature_unit) {
          humiditySensor_temperature_unit = 0;
        }

        humiditySensor_temperature = ( ( ((humiditySensor_temperature - temperatureUnitAddedvalueRelativeToCelsius[humiditySensor_pre_temperature_unit]) /  temperatureUnitvalueRelativeToCelsius[humiditySensor_pre_temperature_unit]) + temperatureUnitAddedvalueRelativeToCelsius[humiditySensor_temperature_unit]) * temperatureUnitvalueRelativeToCelsius[humiditySensor_temperature_unit]);

        humiditySensor_pre_temperature_unit = humiditySensor_temperature_unit;
      }
      
      humiditySensor_temperature_str = String(humiditySensor_temperature, 2);
      lengthString_humiditySensor_temperature_str = humiditySensor_temperature_str.length();

      lengthStringEach_temperatureUnit = (temperatureUnit[humiditySensor_temperature_unit]).length();
      
      humiditySensor_humidity_str = String(humiditySensor_humidity, 2) + "%";
      lengthString_humiditySensor_humidity_str = humiditySensor_humidity_str.length();

      lengthStringEach_temperatureUnit = (temperatureUnit[humiditySensor_temperature_unit]).length();
      
      tft.setTextWrap(false);
      tft.fillScreen(tft.color565(0, 0, 26));

      tft.fillRect(39, 2, 50, 11, tft.color565(255, 255, 255));
      tft.setCursor(44, 4);
      tft.setTextColor(tft.color565(0, 0, 0));
      tft.setTextSize(1);
      tft.print("Go back");
      tft.fillTriangle(36, 2, 36, 12, 31, 7, tft.color565(255, 255, 255));
      tft.fillTriangle(91, 2, 91, 12, 96, 7, tft.color565(255, 255, 255));

      tft.fillTriangle(64, 23, 56, 31, 72, 31, tft.color565(15, 15, 15));
      tft.drawTriangle(64, 23, 56, 31, 72, 31, tft.color565(255, 255, 255));
      tft.fillTriangle(64, 139, 56, 131, 72, 131, tft.color565(15, 15, 15));
      tft.drawTriangle(64, 139, 56, 131, 72, 131, tft.color565(255, 255, 255));

      tft.setCursor(21, 150);
      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(1);
      tft.print("Humidity sensor");

      tft.fillRect(3, 35, 122, 92, tft.color565(0, 26, 77));
      tft.drawRect(3, 35, 122, 92, tft.color565(255, 255, 255));

      if (lengthString_humiditySensor_temperature_str == 3) {
        tft.setCursor(47, 45);
      }
      else if (lengthString_humiditySensor_temperature_str == 4) {
        tft.setCursor(42, 45);
      }
      else if (lengthString_humiditySensor_temperature_str == 5) {
        tft.setCursor(37, 45);
      }
      else if (lengthString_humiditySensor_temperature_str == 6) {
        tft.setCursor(32, 45);
      }
      else if (lengthString_humiditySensor_temperature_str == 7) {
        tft.setCursor(22, 45);
      }
      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(2);
      tft.print(humiditySensor_temperature_str);

      if (lengthStringEach_temperatureUnit == 6) {
        tft.setCursor(50, 66);
      }
      else if (lengthStringEach_temperatureUnit == 7) {
        tft.setCursor(44, 66);
      }
      else if (lengthStringEach_temperatureUnit == 10) {
        tft.setCursor(36, 66);
      }
      tft.setTextColor(tft.color565(120, 120, 120));
      tft.setTextSize(1);
      tft.print(temperatureUnit[humiditySensor_temperature_unit]);

      
      if (lengthString_humiditySensor_humidity_str == 3) {
        tft.setCursor(47, 88);
      }
      else if (lengthString_humiditySensor_humidity_str == 4) {
        tft.setCursor(42, 88);
      }
      else if (lengthString_humiditySensor_humidity_str == 5) {
        tft.setCursor(37, 88);
      }
      else if (lengthString_humiditySensor_humidity_str == 6) {
        tft.setCursor(32, 88);
      }
      else if (lengthString_humiditySensor_humidity_str == 7) {
        tft.setCursor(22, 88);
      }
      tft.setTextColor(tft.color565(255, 255, 255));
      tft.setTextSize(2);
      tft.print(humiditySensor_humidity_str);

      tft.setCursor(43, 109);
      tft.setTextColor(tft.color565(120, 120, 120));
      tft.setTextSize(1);
      tft.print("humidity");
      
    }
    
    humiditySensor_display_update_require = false;
  }
  else if (humiditySensor_display_update_require == false)
  {
    // pass
  }
}

