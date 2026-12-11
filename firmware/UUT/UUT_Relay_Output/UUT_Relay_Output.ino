const int relay_pin = 32;
const int feedback = 33;

void setup() {
  Serial.begin(115200);
  pinMode(relay_pin, OUTPUT);
  pinMode(feedback, INPUT_PULLUP);
  digitalWrite(relay_pin, LOW);
  Serial.println("EFTS Output Test");

}

void loop() {
  digitalWrite(relay_pin, HIGH);
  Serial.println("RELAY COMMAND: ON");
  delay(100);
  if(!digitalRead(feedback)){
    Serial.println("RELAY ON TEST: PASS");
  }else{
    Serial.println("RELAY ON TEST: FAIL");
  }

  delay(3000);

  digitalWrite(relay_pin, LOW);
  Serial.println("RELAY COMMAND: OFF");
  delay(100);
  if(digitalRead(feedback)){
    Serial.println("RELAY OFF TEST: PASS");
  }else{
    Serial.println("RELAY OFF TEST: FAIL");
  }
  delay(3000);

}
