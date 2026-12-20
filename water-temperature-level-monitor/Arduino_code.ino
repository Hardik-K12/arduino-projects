#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// HC-SR04 pins
const int trigPin = 4;
const int echoPin = 3;

// DS18B20 temperature sensor
const int tempPin = 5;
OneWire oneWire(tempPin);
DallasTemperature sensors(&oneWire);

// Tank height in cm
const float tankHeight = 30.0;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.init();
  lcd.backlight();

  sensors.begin();

  lcd.setCursor(0, 0);
  lcd.print("Water Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read distance using HC-SR04
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  lcd.setCursor(0, 0);

  if (duration == 0) {
    lcd.print("Water: No Echo  ");
    Serial.println("No echo detected");
  } else {
    float distance = duration * 0.0343 / 2.0;

    // Calculate water level
    float level = tankHeight - distance;
    level = constrain(level, 0, tankHeight);

    int percentage = (int)(level * 100.0 / tankHeight);

    lcd.print("Water: ");
    lcd.print(percentage);
    lcd.print("%       ");

    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.print(" cm | Water: ");
    Serial.print(percentage);
    Serial.println("%");
  }

  // Read temperature using DS18B20
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  lcd.setCursor(0, 1);

  if (tempC == DEVICE_DISCONNECTED_C) {
    lcd.print("Temp: Sensor Err");
  } else {
    lcd.print("Temp: ");
    lcd.print(tempC, 1);
    lcd.write(byte(223));
    lcd.print("C       ");

    Serial.print("Temperature: ");
    Serial.print(tempC, 1);
    Serial.println(" C");
  }

  delay(1000);
}
