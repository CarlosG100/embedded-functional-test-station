const int TX_PIN = 17;
const int EN = 27;
void setup() {
  Serial.begin(115200);
  
  pinMode(TX_PIN, OUTPUT);
  digitalWrite(TX_PIN, HIGH);

  
  pinMode(EN, OUTPUT);
  digitalWrite(EN, HIGH);

}

void loop() {
  digitalWrite(TX_PIN, HIGH);

  Serial.println("Logic 1");

  delay(5000);

  digitalWrite(TX_PIN, LOW);
  Serial.println("Logic 0");

  delay(5000);

}
