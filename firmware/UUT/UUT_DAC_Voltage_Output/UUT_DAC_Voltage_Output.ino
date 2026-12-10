const int DAC_PIN = 25;
uint8_t dacValue;
float expVolt;


void setup() {
  Serial.begin(115200);
  Serial.println("EFTS DAC Test");

}

void loop() {
  dacValue = 0;
  dacWrite(DAC_PIN, dacValue);
  expVolt = (dacValue / 255.0) *3.3;
  Serial.print("DAC Value: ");
  Serial.println(dacValue);
  Serial.print("Expected Value: ");
  Serial.println(expVolt, 3);
  Serial.println();
  delay(15000);

  dacValue = 64;
  dacWrite(DAC_PIN, dacValue);
  expVolt = (dacValue / 255.0) *3.3;
  Serial.print("DAC Value: ");
  Serial.println(dacValue);
  Serial.print("Expected Value: ");
  Serial.println(expVolt, 3);
  Serial.println();
  delay(15000);

  dacValue = 128;
  dacWrite(DAC_PIN, dacValue);
  expVolt = (dacValue / 255.0) *3.3;
  Serial.print("DAC Value: ");
  Serial.println(dacValue);
  Serial.print("Expected Value: ");
  Serial.println(expVolt, 3);
  Serial.println();
  delay(15000);

  dacValue = 192;
  dacWrite(DAC_PIN, dacValue);
  expVolt = (dacValue / 255.0) *3.3;
  Serial.print("DAC Value: ");
  Serial.println(dacValue);
  Serial.print("Expected Value: ");
  Serial.println(expVolt, 3);
  Serial.println();
  delay(15000);

  dacValue = 255;
  dacWrite(DAC_PIN, dacValue);
  expVolt = (dacValue / 255.0) *3.3;
  Serial.print("DAC Value: ");
  Serial.println(dacValue);
  Serial.print("Expected Value: ");
  Serial.println(expVolt, 3);
  Serial.println();
  delay(15000);

}
