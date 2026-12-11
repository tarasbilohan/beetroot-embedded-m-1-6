#include <Arduino.h>

#define ADC_PIN 4
#define VREF 3100
#define ADC_RESOLUTION 4095
#define DIODE_PIN 15

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 500;

boolean isDiodeOn = false;

int RawToMillivolts(int adcRawData)
{
  return ((long)adcRawData * VREF) / ADC_RESOLUTION;
}

float calcRelativeErrorPercent(int calcVoltageMv, int calibVoltageMv)
{
  if (calibVoltageMv == 0)
  {
    return 0.0;
  }

  return ((float)abs(calcVoltageMv - calibVoltageMv) * 100.0) / calibVoltageMv;
}

void handleDiode(int sensorVoltageMv)
{
  boolean isDiodeOn = sensorVoltageMv < 2000;
  Serial.print("Handle diode\n   ");
  Serial.printf("Input voltage (mV): %d; Diode state: %s\n", sensorVoltageMv,
                isDiodeOn ? "ON" : "OFF");
  digitalWrite(DIODE_PIN, isDiodeOn ? HIGH : LOW);
}

void setup()
{
  // Start the Serial Monitor
  Serial.begin(115200);
  delay(1000);

  pinMode(DIODE_PIN, OUTPUT);

  // Set the ADC resolution to 12 bits (0-4095)
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    // Read the ADC RAW value
    int adcRawData = analogRead(ADC_PIN);

    // Convert the RAW value to millivolts
    int calcVoltageMv = RawToMillivolts(adcRawData);

    // Read the millivolts
    int calibVoltageMv = analogReadMilliVolts(ADC_PIN);

    float relErrorPercent = calcRelativeErrorPercent(calcVoltageMv, calibVoltageMv);

    Serial.printf("Debug\n   ");
    Serial.printf("ADC value %d; Millivolts %d; Millivolts %d; Relative Error %.1f%%\n", adcRawData,
                  calcVoltageMv, calibVoltageMv, relErrorPercent);

    handleDiode(calibVoltageMv);

    Serial.println("");
  }
}