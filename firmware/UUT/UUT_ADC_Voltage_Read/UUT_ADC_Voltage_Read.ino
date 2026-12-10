const int ADC = 35;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC, ADC_11db);

}

void loop() {
  int adcCount = analogRead(ADC);
  uint32_t milVolt = analogReadMilliVolts(ADC);
  float volt = milVolt / 1000.0;

  Serial.print("Raw ADC Count: ");
  Serial.println(adcCount);
  Serial.print("Millivolts: ");
  Serial.println(milVolt);
  Serial.print("Volts: ");
  Serial.println(volt, 3);
  
  delay(1000);

}
