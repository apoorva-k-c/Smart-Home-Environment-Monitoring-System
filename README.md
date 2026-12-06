# Smart Home Environment Monitoring System

**Internship:** Maincrafts Internship — Embedded Systems & IoT, Task 1  
**Controller:** Arduino Uno  
**Implementation:** Arduino sketch with Wokwi online simulation

## Project overview
This project monitors environmental conditions using a DHT22 temperature and humidity sensor, a photoresistor (LDR) for light level, and an HC-SR04 ultrasonic sensor for distance. Readings are displayed on a 16×2 I2C LCD and printed to the Serial Monitor. A red LED and buzzer indicate an alert; a green LED indicates normal operation.

## Features
- Temperature and humidity monitoring using DHT22
- Light-level measurement using an LDR analog input
- Distance measurement using HC-SR04
- LCD display and Serial Monitor output
- Threshold-based alert logic using LEDs and buzzer

## Components
- Arduino Uno
- DHT22 sensor
- Photoresistor / LDR sensor module
- HC-SR04 ultrasonic sensor
- 16×2 I2C LCD
- Piezo buzzer
- Red LED and green LED
- 220 Ω LED current-limiting resistors
- Breadboard and jumper wires

## Pin connections

| Component | Pin | Arduino Uno |
|---|---|---|
| DHT22 | DATA | D2 |
| HC-SR04 | TRIG | D3 |
| HC-SR04 | ECHO | D4 |
| Buzzer | Positive | D5 |
| Green LED | Anode through 220 Ω | D6 |
| Red LED | Anode through 220 Ω | D7 |
| LDR module | AO | A0 |
| LCD I2C | SDA | A4 |
| LCD I2C | SCL | A5 |
| Sensors / LCD | VCC | 5V |
| Sensors / LCD | GND | GND |

Connect all grounds to a common GND. The LDR module's digital output (DO) is not used. Confirm the component pin labels in the simulator before wiring.

## Software and libraries
- Wokwi Arduino simulator: https://wokwi.com/
- DHT sensor library by Adafruit
- Adafruit Unified Sensor (dependency, if requested by the library)
- LiquidCrystal I2C

## Run the project
1. Open the Wokwi project: https://wokwi.com/projects/482671949564165121
2. Open `sketch.ino` or copy the code from `src/SmartHomeMonitor.ino`.
3. Ensure the required libraries are added in Library Manager.
4. Start the simulation.
5. Open the Serial Monitor and observe the readings.
6. Click the sensor components to change their simulated values and repeat the tests.

## Alert logic
The system sets the status to ALERT if any of the following is true:
- DHT22 temperature reading is at least 35 °C
- DHT22 humidity reading is at least 75%
- LDR analog reading is at or below 350
- HC-SR04 measures a valid distance of 20 cm or less
- DHT22 returns an invalid reading

Otherwise, the system reports NORMAL. These are demonstration thresholds and should be calibrated before use in a real environment.

## Simulation test observations

| Test | Temperature | Humidity | Light ADC | Distance | Observed status |
|---|---:|---:|---:|---:|---|
| Normal condition | 24.8 °C | 50% | 628 | 50.15 cm | NORMAL |
| Alert condition | 24.8 °C | 50% | 414 | 16.04 cm | ALERT |

The values above are transcribed from the supplied Wokwi Serial Monitor screenshots. The alert test meets the distance threshold (16.04 cm ≤ 20 cm). The normal test has values outside all alert thresholds.

## Evidence
- `images/circuit_and_normal_output.png` — circuit and normal-condition screenshot
- `images/normal_condition.png` — normal-condition Serial Monitor and circuit screenshot
- `images/alert_condition.png` — alert-condition Serial Monitor and circuit screenshot

## Repository structure
```text
.
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── SmartHomeMonitor.ino
├── documentation/
│   ├── Project_Report.pdf
│   └── Project_Report.docx
├── images/
│   ├── circuit_and_normal_output.png
│   ├── normal_condition.png
│   └── alert_condition.png
├── simulation/
│   └── Wokwi_Link.txt
└── testing/
    └── Test_Results.md
```

## Limitations and future improvements
This is a simulator-based prototype, not a physically assembled hardware prototype. Future improvements could include physical hardware validation, sensor calibration, Wi-Fi connectivity using ESP32, MQTT cloud monitoring, data logging and mobile notifications.

## Author details
Name: Apoorva K C  
USN: 1DB23EC020  
College: Don Bosco Institute of Technology
