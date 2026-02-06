#include <Arduino.h>
#include "WiFi.h"

#define RXD2 16
#define TXD2 17

#define DELAY_ENVOI 30000 // Envoi ttes les 30s

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  
  WiFi.mode(WIFI_STA); //mode station sans se connecter
  WiFi.disconnect();

  Serial.println("=== Initialisation GÉOLOC WiFi LoRa ===");

  // Config du LoRa-E5 
  Serial2.println("AT+MODE=LWOTAA");
  delay(500);
  Serial2.println("AT+ID=DevEUI,70B3D57ED00735F3");
  delay(500);
  Serial2.println("AT+ID=AppEUI,0000000000000000");
  delay(500);
  Serial2.println("AT+KEY=APPKEY,E981A67FD0B15A87C30A545698532F27");
  delay(500);
  Serial2.println("AT+DR=0");
  delay(500);
  
  Serial.println("Demande de JOIN au réseau TTN...");
  Serial2.println("AT+JOIN");
  delay(5000); 
}

unsigned long chrono = 0;

void loop() {
  if (millis() - chrono > DELAY_ENVOI) {
    chrono = millis();
    scannerEtEnvoyer();
  }

  if (Serial2.available()) { // Affiche les réponses du modem LoRa
    String response = Serial2.readString();
    Serial.print("LoRa-E5 dit : ");
    Serial.println(response);
  }
}

void scannerEtEnvoyer() {
  Serial.println("\nScan WiFi en cours");
  
  int n = WiFi.scanNetworks(false, false, false, 100); 
  
  if (n > 0) {
    uint8_t* bssid = WiFi.BSSID(0); // On récupère MAC/RSSI de la meilleure borne (index 0)
    int8_t rssi = (int8_t)WiFi.RSSI(0);

    if (bssid != nullptr) {
      char payload[15]; 
      sprintf(payload, "%02X%02X%02X%02X%02X%02X%02X", 
              bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5], 
              (uint8_t)rssi);
      Serial.print("Borne détectée : "); Serial.println(WiFi.BSSIDstr(0));
      Serial.print("Puissance (RSSI) : "); Serial.print(rssi); Serial.println(" dBm");

      Serial.print("Envoi LoRa : AT+MSGHEX="); Serial.println(payload); // Commande d'envoi LoRa
      Serial2.print("AT+MSGHEX=");
      Serial2.println(payload);
    }
  } else {
    Serial.println("Aucun WiFi trouvé à proximité.");
  }
  
  // Nettoyage de la mémoire du scan
  WiFi.scanDelete();
}