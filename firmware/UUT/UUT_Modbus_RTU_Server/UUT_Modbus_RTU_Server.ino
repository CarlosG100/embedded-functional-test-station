#include <ModbusRTU.h>

ModbusRTU mb;

const int RX_PIN = 16;
const int TX_PIN = 17;
const int EN = 27;
void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8E1, RX_PIN, TX_PIN);

  mb.begin(&Serial2, EN);
  mb.server(1);
  mb.addHreg(0,100);

  Serial.println("SERVER IS READY");

}

void loop() {
  mb.task();

}
