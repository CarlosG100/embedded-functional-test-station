#include <Thermistor.h>
#include <NTC_Thermistor.h>

NTC_Thermistor_ESP32 thermistor(
    34,
    10000,
    10000,
    25,
    3435,
    3300,
    4095
);

const int ADC_PIN = 34;
const int fixedR = 10000;
const float supplyVolt = 3.3;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);
  Serial.println("Thermistor Input Test");

}

void loop() {
  int rawADC = analogRead(ADC_PIN);
  uint32_t milVolts = analogReadMilliVolts(ADC_PIN);
  float vOUT = milVolts/1000.0;

  if(milVolts <= 100 || rawADC <= 10){
    Serial.println("Sensor Fault: SHORT CIRCUIT");
  }else if(milVolts >= 3000 || rawADC >= 4090){
    Serial.println("Sensor Fail: OPEN CIRCUIT");
  }else{
    Serial.println("Sensor Status: NORMAL");
    float difference = supplyVolt - vOUT;

    float ratio = vOUT / difference;

    float rNTC = ratio * fixedR;

    float tempC = thermistor.readCelsius();
    float tempF = thermistor.readFahrenheit();
    float tempK = thermistor.readKelvin();

    Serial.print("raw ADC: ");
    Serial.println(rawADC);
    Serial.print("Millivolts: ");
    Serial.println(milVolts);
    Serial.print("Voltage: ");
    Serial.println(vOUT, 3);
    Serial.print("Thermistor Resistance: ");
    Serial.print(rNTC);
    Serial.println(" ohms");
    Serial.print("Thermistor Resistance: ");
    Serial.print(rNTC/1000);
    Serial.println(" kOhm");
    Serial.print("Celsius: ");
    Serial.println(tempC);
    Serial.print("Fahrenheit: ");
    Serial.println(tempF);
    Serial.print("Kelvin: ");
    Serial.println(tempK);

  }

  delay(3000);


}
