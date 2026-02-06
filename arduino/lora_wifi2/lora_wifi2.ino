#include <Arduino.h>
#include "WiFi.h"

#define RXD2 16
#define TXD2 17
#define DELAY_ENVOI 30000 // Envoi ttes les 30s

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2); 
  
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.println("=== TRACKER V2 : FILTRAGE HOTSPOTS ===");

  // Config du LoRa-E5 (Commandes AT)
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
  
  Serial.println("Demande de connexion (JOIN)...");
  Serial2.println("AT+JOIN");
  delay(5000); 
}

unsigned long chrono = 0; 

void loop() {
  if (millis() - chrono > DELAY_ENVOI) {
    chrono = millis();
    scannerEtEnvoyerFiltre();
  }

  if (Serial2.available()) {
    String rep = Serial2.readString();
    Serial.print("Reponse module: ");
    Serial.println(rep);
  }
}

// Fonction pour scanner/filtrer les adresses MAC privees (tel)
void scannerEtEnvoyerFiltre() {
  Serial.println("\n--- Scan WiFi (Filtrage LAA actif) ---");
  
  int n = WiFi.scanNetworks(false, false, false, 100); 
  
  if (n == 0) {
    Serial.println("Rien trouve.");
    return;
  }

  int compteur = 0;
  Serial2.print("AT+MSGHEX="); // On commence la commande AT

  for (int i = 0; i < n && compteur < 3; i++) {
    uint8_t* mac = WiFi.BSSID(i);
    
    // VERIFICATION DU BIT LAA 
    // Si le 2eme bit du 1er octet est à 1, c'est un hotspot mobile/prive
    // On ne garde que les bornes fixes (bit à 0)
    if ((mac[0] & 0x02) == 0) { 
      compteur++;
      int8_t rssi = (int8_t)WiFi.RSSI(i);

      char bloc[15]; 
      sprintf(bloc, "%02X%02X%02X%02X%02X%02X%02X", 
              mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], (uint8_t)rssi);

      Serial2.print(bloc); // On ajoute les 7 octets à la suite
      
      Serial.print("Borne détectée : "); Serial.print(WiFi.SSID(i));
      Serial.print(" ["); Serial.print(bloc); Serial.println("]");
    } else {
      Serial.print("Hotspot ignore : "); Serial.println(WiFi.SSID(i));
    }
  }

  Serial2.println(""); // On valide la ligne de commande AT
  
  if (compteur == 0) {
    Serial.println("Pas de borne d'infrastructure trouvee.");
  } else {
    Serial.print("Envoi termine : "); Serial.print(compteur); Serial.println(" bornes.");
  }

  WiFi.scanDelete();
}