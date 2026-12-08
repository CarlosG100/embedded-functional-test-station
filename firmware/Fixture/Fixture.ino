
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Serial.println("EFTS Fixture Controller");
  Wire.begin(21,22);
  Wire.setClock(100000);
}

void loop() {
  Wire.beginTransmission(0x40);
  Wire.write(0x01);
  Wire.endTransmission(false);
  Wire.requestFrom(0x40, 2);
  int x = Wire.available();
  if(x == 2){
    uint8_t highByte = Wire.read();
    uint8_t lowByte = Wire.read();

    int16_t value = 0;

    value = highByte << 8;
    value = value | lowByte;

    float shuntVolt = value * .00001;

    float currentAmp = shuntVolt / 0.1;

    float currentmA = currentAmp * 1000;



    Serial.print(highByte, HEX);
    Serial.println(" High Byte");
    Serial.print(lowByte, HEX);
    Serial.println(" Low Byte");
    Serial.print(value, HEX);
    Serial.println(" 16 Bit");
    Serial.print(value, DEC);
    Serial.println(" raw count");
    Serial.print(shuntVolt,5);
    Serial.println("V");
    Serial.print(currentAmp,4);
    Serial.println("A");
    Serial.print(currentmA,2);
    Serial.println("mA");
    
  }else{
    Serial.println("Register read failed");
  }

  delay(1000);

}
