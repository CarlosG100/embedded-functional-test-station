void setup() {
  Serial.begin(115200);
  Serial.println("EFTS UUT");
  Serial.println("Firmware Version: 1.0");
  Serial.println("UUT READY");
}

String command = "";
char x; 
void loop() {
  if(Serial.available() > 0){
    x = Serial.read();

    if(x == '\n'){
      if(command == "PING"){
        Serial.println("PONG");
      }else if(command == "VERSION?"){
        Serial.println("1.0");
      }else{
        Serial.println("Error");
      }

      command = "";
    }else{
      command += x;
    }

  }
}
