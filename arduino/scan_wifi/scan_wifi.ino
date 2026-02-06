#include "WiFi.h"

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA); // Mode passif
    WiFi.disconnect();
}

void loop() {
    printf("\nNouveau Scan\n");
    int n = WiFi.scanNetworks();
    
    if (n > 0) {
        for (int i = 0; i < n; ++i) {
            printf("SSID: %s | MAC: %s | RSSI: %d | Canal: %d\n", 
                   WiFi.SSID(i).c_str(), 
                   WiFi.BSSIDstr(i).c_str(), 
                   WiFi.RSSI(i), 
                   WiFi.channel(i));
        }
    }
    delay(10000); //10s
}