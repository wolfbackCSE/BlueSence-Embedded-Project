#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>

#define ONE_WIRE_BUS 3      // Pin connected to DS18B20 (D3)
#define BUZZER_PIN 2        // Pin connected to buzzer
#define pHSense A0          // Analog pin for pH sensor
#define turbidityPin A1     // Pin connected to turbidity sensor
#define samples 10          // Number of samples for averaging
#define adc_resolution 1024.0  // ADC resolution

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void initializeSystem() {
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  delay(100);

  sensors.begin();
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(turbidityPin, INPUT);

  Serial.println("System initialized.");
  lcd.setCursor(0, 0);
  lcd.print("BlueSense");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

float calculatePH(float voltage) {
  return 7 + ((2.5 - voltage) / 0.18);
}

void readAndDisplayTemperature() {
  sensors.requestTemperatures();
  float temperature = sensors.getTempCByIndex(0);

  if (temperature == -127.00) {
    Serial.println("Error: Could not read temperature!");
    lcd.setCursor(0, 0);
    lcd.print("Temp: Error");
    tone(BUZZER_PIN, 600);
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");
    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.print(temperature);
    lcd.print("C ");

    if (temperature < 10 || temperature > 50) {
      tone(BUZZER_PIN, 600);
    } else {
      noTone(BUZZER_PIN);
    }
  }
}

float readPH() {
  int measurings = 0;
  for (int i = 0; i < samples; i++) {
    measurings += analogRead(pHSense);
    delay(10);
  }

  float voltage = 5.0 / adc_resolution * measurings / samples;
  float phValue = calculatePH(voltage) + 1;

  Serial.print("pH= ");
  Serial.println(phValue);

  return phValue;
}

void displayPH(float phValue) {
  lcd.setCursor(8, 0);
  lcd.print("pH:");
  lcd.print(phValue);

  if (phValue < 3 || phValue > 11) {
    tone(BUZZER_PIN, 600);
  } else {
    noTone(BUZZER_PIN);
  }
}

void readAndDisplayTurbidity() {
  int sensorValue = 0;
  for (int i = 0; i < samples; i++) {
    sensorValue += analogRead(turbidityPin);
    delay(10);
  }
  sensorValue /= samples;

  float voltage = sensorValue * (5.0 / adc_resolution);

  float ntu;
  if (voltage >= 2.5) {
    ntu = 0;
  } else {
    ntu = -1120.4 * (voltage * voltage) + 5742.3 * voltage - 4353.8;
    ntu -= 2650;
  }

  if (ntu < 0) {
    ntu = 0;
  }

  Serial.print("Turbidity (NTU): ");
  Serial.println(ntu, 1);

  lcd.setCursor(0, 1);
  lcd.print("Turb:");
  lcd.print(ntu, 1);
  lcd.print(" NTU ");
  delay(500);
}

void setup() {
  initializeSystem();
}

void loop() {
  readAndDisplayTemperature();
  float phValue = readPH();
  displayPH(phValue);
  readAndDisplayTurbidity();
  delay(3000);
}
