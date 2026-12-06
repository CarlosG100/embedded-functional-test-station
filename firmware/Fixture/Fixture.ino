
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Serial.println("EFTS Fixture Controller");
  Wire.begin(21,22);
  Wire.setClock(100000);
}

void loop() {
  Wire.beginTransmission(0x41);
  int x = Wire.endTransmission();
  if(x == 0){
    Serial.println("INA219 DETECTED");
  }else{
    Serial.println("INA219 NOT DETECTED");
    Serial.println(x);
  }

  delay(1000);

}
