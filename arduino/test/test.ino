#include <Arduino.h>

void setup() {
  Serial.begin(115200);  
  Serial2.begin(9600, SERIAL_8N1, 16, 17); // Liaison avec LoRa-E5
  
  delay(1000);
  Serial.println("Test com avec LoRa-E5");
  
  Serial2.println("AT"); //Commande AT
}

void loop() {
  if (Serial2.available()) { //s'il repond
    String response = Serial2.readString();
    Serial.print("Réponse du module : ");
    Serial.println(response);
  }
}