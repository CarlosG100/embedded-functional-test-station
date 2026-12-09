const int EN = 27;

void setup() {
  Serial.begin(115200);

  pinMode(EN, OUTPUT);
  digitalWrite(EN, LOW);

  Serial2.begin(9600, SERIAL_8N1, 16, 17);


}

void loop() {
  digitalWrite(EN, HIGH);
  Serial2.println("HELLO");
  Serial2.flush();
  digitalWrite(EN, LOW);

  Serial.println("RS485 message sent");

delay(1000);
}
