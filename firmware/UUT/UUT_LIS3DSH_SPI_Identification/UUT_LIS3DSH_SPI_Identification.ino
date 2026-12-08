#include <SPI.h>
const int CS_PIN = 5;


void setup() {
Serial.begin(115200);
Serial.println("EFTS UUT");
pinMode(CS_PIN, OUTPUT);
digitalWrite(CS_PIN, HIGH);
SPI.begin(18, 19, 23, CS_PIN);
}

void loop() {
  SPI.beginTransaction(
    SPISettings(100000, MSBFIRST, SPI_MODE3)
  );
  digitalWrite(CS_PIN, LOW);

  uint8_t regAddress = 0x0F;

  uint8_t mask = 1 << 7;

  uint8_t combined = regAddress | mask;

  uint16_t transmission;

  transmission = combined << 8;

  transmission = transmission | 0xFF;

  uint16_t response = SPI.transfer16(transmission);

  uint8_t returned = response & 0x00FF;

  digitalWrite(CS_PIN, HIGH);

  SPI.endTransaction();

  Serial.println(returned, HEX);

  if(returned == 0x3F){
    Serial.println("PASS");
  }else{
    Serial.println("FAIL");
  }

  delay(1000);
}
