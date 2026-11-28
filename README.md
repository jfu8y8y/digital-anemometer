# Low-Cost Digital Anemometer

A low-cost digital anemometer built with Arduino Uno to measure rotational speed (RPM) and wind speed using an infrared (IR) optical sensor and a 16x2 I2C LCD display.

## How It Works
- An IR sensor detects each pass of the rotor blade and triggers an external hardware interrupt (INT0 on Pin D2) on the FALLING edge.
- Every 1000 ms (using a non-blocking millis() timer), the pulse count is converted into RPM and wind speed based on the rotor radius and calibration factor.
- Live readings are displayed on the 16x2 I2C LCD and printed to the Serial Monitor (9600 baud).

## Hardware Components
- Arduino Uno
- 16x2 LCD Display with I2C Backpack (Address 0x27)
- 3-Pin IR Sensor Module
- Rotor assembly (0.08 m radius)

## Wiring / Pinout

| Component | Module Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| 16x2 I2C LCD | GND | GND |
| 16x2 I2C LCD | VCC | 5V |
| 16x2 I2C LCD | SDA | A4 |
| 16x2 I2C LCD | SCL | A5 |
| IR Sensor | GND | GND |
| IR Sensor | VCC | 5V |
| IR Sensor | OUT | D2 (INT0) |

## Required Library
- LiquidCrystal_I2C by Frank de Brabander (Install via Arduino IDE Library Manager).

## Default Calibration Parameters
- pulsesPerRev: 1
- rotorRadiusMeters: 0.08
- calibrationFactor: 2.5
