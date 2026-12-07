
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Serial.println("EFTS Fixture Controller");
  Wire.begin(21,22);
  Wire.setClock(100000);
}

void loop() {
  int x = 0;

  Serial.println("Scanning I2C bus");
  for(int i = 0x08; i <= 0x77; i++){
    Wire.beginTransmission(i);
    int j = Wire.endTransmission();

    if(j == 0){
      Serial.print("Device Found At: ");
      Serial.println(i, HEX);
      x++;
    }
  }

  Serial.print("Total devices found: ");
  Serial.println(x);

  delay(1000);
}
