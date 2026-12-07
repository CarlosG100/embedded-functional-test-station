
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Serial.println("EFTS Fixture Controller");
  Wire.begin(21,22);
  Wire.setClock(100000);
}

void loop() {
  Wire.beginTransmission(0x40);
  Wire.write(0x00);
  Wire.endTransmission(false);
  Wire.requestFrom(0x40, 2);
  int x = Wire.available();
  if(x == 2){
    uint8_t highByte = Wire.read();
    uint8_t lowByte = Wire.read();

    uint16_t value = 0;

    value = highByte << 8;
    value = value | lowByte;

    uint16_t mask = 1 << 13;
    uint16_t mask2 = 3 << 11;

    uint16_t result = value & mask;
    result = result >> 13;

    uint16_t result2 = value & mask2;
    result2 = result2 >> 11;


    Serial.println(highByte, HEX);
    Serial.println(lowByte, HEX);
    Serial.println(value, HEX);
    Serial.println(result, HEX);
    Serial.println(result2, HEX);
  }else{
    Serial.println("Register read failed");
  }

  delay(1000);

}
