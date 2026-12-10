#include <ModbusRTU.h>

ModbusRTU mb;

const int RX_PIN = 16;
const int TX_PIN = 17;
const int EN = 27;
const int ADC = 35;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8E1, RX_PIN, TX_PIN);
  mb.begin(&Serial2, EN);
  mb.server(1);
  mb.addHreg(0, 100);
  mb.addHreg(1,0);
  mb.addHreg(2, 0);
  analogReadResolution(12);
  analogSetPinAttenuation(ADC, ADC_11db);
}

void loop() {
  mb.task();

  int adcCount = analogRead(ADC);
  uint32_t milVolts = analogReadMilliVolts(ADC);

  mb.Hreg(1, adcCount);
  mb.Hreg(2, milVolts);
}
