

#include <Wire.h>
void setup() {
  Serial.begin(115200);
  Serial.println("EFTS UUT");
  Wire.begin(21,22);
  Wire.setClock(100000);

}

void loop() {
  Wire.beginTransmission(0x1E);
  Wire.write(0x0F);
  Wire.endTransmission(false);
  Wire.requestFrom(0x1E, 1);
  int x = Wire.available();
  if(x == 1){
    uint8_t value = Wire.read();
    Serial.println(value, HEX);

    if(value == 0x3F){
      Serial.println("LIS3DSH Identification: PASS");
    }else{
      Serial.println("LIS3DSH Identification: FAIL");
    }
  }else{
    Serial.println("ERROR");
  }

  delay(1000);

}
