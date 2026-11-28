/*
 * Low-Cost Digital Anemometer
 * ---------------------------------------------------------------
 * Board   : Arduino Uno
 * Display : 16x2 LCD with I2C backpack
 *             GND -> GND | VCC -> 5V | SDA -> A4 | SCL -> A5
 * Sensor  : 3-pin IR sensor module
 *             GND -> GND | VCC -> 5V | OUT -> D2 (interrupt INT0)
 *
 * Library : "LiquidCrystal I2C" by Frank de Brabander
 *           (Arduino IDE: Sketch > Include Library > Manage Libraries,
 *            search "LiquidCrystal I2C" and install, then #include <LiquidCrystal_I2C.h>)
 *
 * How it works:
 *   - Each time the rotor blade/slot passes the IR sensor, OUT goes
 *     LOW (FALLING edge) and the ISR increments a pulse counter.
 *   - Every 1000 ms (non-blocking millis() timer) the pulses are
 *     read, converted to RPM and wind speed, and shown on the LCD
 *     and Serial Monitor (9600 baud).
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ======================= USER CONFIGURATION =======================
const unsigned int pulsesPerRev     = 1;    
const float        rotorRadiusMeters = 0.08;  
const float        calibrationFactor = 2.5;   
// ==================================================================

// ------------------------- Pin / LCD setup ------------------------
const byte SENSOR_PIN = 2;                   


LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ------------------------- Timing ---------------------------------
const unsigned long UPDATE_INTERVAL_MS = 1000UL;  // Measurement window
unsigned long lastUpdate = 0;

// ------------------------- Shared with ISR ------------------------
volatile unsigned int pulseCount = 0;        // Incremented inside the ISR

// ------------------------- Interrupt Service Routine --------------

void countPulse() {
  pulseCount++;
}

// ------------------------- Helper: LCD row writer -----------------

void printRow(byte row, const char *text) {
  lcd.setCursor(0, row);
  byte len = 0;
  while (text[len] != '\0' && len < 16) {
    lcd.write(text[len]);
    len++;
  }
  while (len < 16) {            // pad remaining columns with spaces
    lcd.write(' ');
    len++;
  }
}

// ------------------------- Setup ----------------------------------
void setup() {
  Serial.begin(9600);

  // LCD initialisation + startup screen
  lcd.init();
  lcd.backlight();
  lcd.clear();                  
  printRow(0, "Digital");
  printRow(1, "Anemometer");
  delay(1500);                  

  lcd.clear();                  
  printRow(0, "Speed:  0.00 m/s");
  printRow(1, " 0.0km/h    0RPM");

  // Sensor input and interrupt
  pinMode(SENSOR_PIN, INPUT);  
  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), countPulse, FALLING);

  Serial.println(F("Digital Anemometer ready."));
  Serial.println(F("RPM, m/s, km/h"));

  lastUpdate = millis();
}

// ------------------------- Main loop ------------------------------
void loop() {
  unsigned long now = millis();

  
  if (now - lastUpdate >= UPDATE_INTERVAL_MS) {
    lastUpdate += UPDATE_INTERVAL_MS;

    
    noInterrupts();
    unsigned int pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    // ---- Calculations ----
    float rpm        = (pulses / (float)pulsesPerRev) * 60.0;
    float speed_ms   = ((2.0 * PI * rotorRadiusMeters * rpm) / 60.0) * calibrationFactor;
    float speed_kmh  = speed_ms * 3.6;

    // ---- Format for LCD (dtostrf is used because AVR printf lacks %f) ----
    char msStr[8];
    char kmhStr[8];
    char line1[24];
    char line2[24];

    dtostrf(speed_ms,  5, 2, msStr);   
    dtostrf(speed_kmh, 4, 1, kmhStr);  

    snprintf(line1, sizeof(line1), "Speed: %s m/s", msStr);         
    snprintf(line2, sizeof(line2), "%skm/h %4uRPM", kmhStr, (unsigned int)rpm); 

    printRow(0, line1);
    printRow(1, line2);

    // ---- Serial output for testing ----
    Serial.print(F("RPM: "));
    Serial.print(rpm, 1);
    Serial.print(F(" | m/s: "));
    Serial.print(speed_ms, 2);
    Serial.print(F(" | km/h: "));
    Serial.println(speed_kmh, 2);
  }

  
}
