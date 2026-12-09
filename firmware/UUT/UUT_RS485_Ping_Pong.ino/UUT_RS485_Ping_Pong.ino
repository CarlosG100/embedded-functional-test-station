const int EN = 27;
String received;

void setup() {
  Serial.begin(115200);
  pinMode(EN, OUTPUT);
  digitalWrite(EN, LOW);
  Serial2.begin(9600, SERIAL_8N1, 16,17);
}

void loop() {
  int bytes = Serial2.available();
  if(bytes > 0){
    char letter = Serial2.read();
    if(letter == '\n'){
      Serial.println(received);
      if(received == "PING"){
        delay(10);
        digitalWrite(EN, HIGH);
        Serial2.println("PONG");
        Serial2.flush();
        digitalWrite(EN, LOW);
      }
      received = "";
    }else if(letter != '\r'){
      received = received + letter;
    }
  }

  }


