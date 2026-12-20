# Water Temperature & Level Monitor

Measures water temperature and water level using an Arduino Nano and shows both readings live on a 16x2 LCD.

## Components
- Arduino Nano
- DS18B20 temperature sensor
- Ultrasonic sensor
- 16x2 LCD

## How it works
- The DS18B20 sensor measures the water temperature.
- The ultrasonic sensor measures the distance to the water surface, which gives the water level.
- The Arduino Nano reads both sensors and displays the readings on the LCD.

## Hardware setup
![Hardware setup 1](WhatsApp%20Image%202026-12-20%20at%2012.42.01%20AM.jpeg)
![Hardware setup 2](WhatsApp%20Image%202026-12-20%20at%2012.42.01%20AM%20%281%29.jpeg)

## Wokwi simulation
![Wokwi simulation](Screenshot%202026-12-20%20140741.png)

## Code
See [Arduino_code.ino](Arduino_code.ino)
