#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the LCD (0x27 is the standard address)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// A0 maps to ATmega8 Physical Pin 23 (PC0)
const int thermistorPin = A0;

// Thermistor parameters (10k NTC)
const float seriesResistor = 10000.0;    
const float nominalResistance = 10000.0; 
const float nominalTemperature = 25.0;   
const float bCoefficient = 3950.0;       

void setup() {
  // Initialize the LCD and turn on the backlight
  lcd.init();
  lcd.backlight();
  
  // Boot screen
  lcd.setCursor(0, 0);
  lcd.print("System Boot...");
  lcd.setCursor(0, 1);
  lcd.print("welcome sreenath");
  delay(2000);
  lcd.clear();

 
  
}

void loop() {
  // Read the raw analog value (0-1023)
  int analogValue = analogRead(thermistorPin);

  // 1. Calculate the resistance of the thermistor
  float resistance = seriesResistor / ((1023.0 / analogValue) - 1.0);

  // 2. Calculate temperature in Celsius
  float tempC;
  tempC = resistance / nominalResistance;       // (R/Ro)
  tempC = log(tempC);                           // ln(R/Ro)
  tempC /= bCoefficient;                        // 1/B * ln(R/Ro)
  tempC += 1.0 / (nominalTemperature + 273.15); // + (1/To)
  tempC = 1.0 / tempC;                          // Invert
  tempC -= 273.15;                              // Convert absolute temp to Celsius

  // 3. Calculate temperature in Fahrenheit
  float tempF = (tempC * 9.0 / 5.0) + 32.0;

  // 4. Update the I2C LCD - Top Row (Celsius)
  lcd.setCursor(0, 0);
  lcd.print("Temp C: ");
  lcd.print(tempC);
  lcd.print((char)223); // Standard ASCII degree symbol
  lcd.print("C  ");     // Clear leftover characters

  // 5. Update the I2C LCD - Bottom Row (Fahrenheit)
  lcd.setCursor(0, 1);
  lcd.print("Temp F: ");
  lcd.print(tempF);
  lcd.print((char)223); // Standard ASCII degree symbol
  lcd.print("F  ");     // Clear leftover characters

  // Wait 1 second before taking the next reading
  delay(500); 
}