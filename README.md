
# Mini-Projet : Géolocalisation à partir du WiFi Sniffing avec LoRaWAN

Solution de localisation sans GPS basee sur le scan des bornes WiFi (BSSID) et la transmission via LoRaWAN vers un serveur de calcul.

## Structure du depot

-   **arduino/**  : Codes pour ESP32 et module LoRa-E5. Le dossier  `lora_wifi_v2`  contient la version finale avec filtrage du bit LAA.
    
-   **nodered/**  : Flux JSON pour l'interface entre TTN et le backend. Inclus le code du Payload Formatter.
    
-   **python/**  : Scripts de traitement de donnees et serveur.
    
    -   `main.py`  : Serveur FastAPI calculant la position par barycentre pondere.
        
    -   `filter_wigle.py`  : Script de tri pour isoler les balises fixes.
        
    -   `raw_wifi.csv`  et  `filtered_wifi.csv`  : Bases de donnees de reference.
        

## Points cles techniques

1.  **Filtrage MAC**  : Le tracker analyse le bit LAA du BSSID pour ignorer les points d'acces mobiles (smartphones).
    
2.  **Payload LoRaWAN**  : Transmission de 21 octets correspondant aux 3 meilleures bornes detectees (7 octets par borne : 6 pour la MAC + 1 pour le RSSI).
    
3.  **Algorithme**  :  `main.py`  convertit le RSSI en distance pour appliquer un barycentre pondere, permettant une precision accrue par rapport a une simple moyenne de positions.
    

## Utilisation

1.  Lancer le serveur :  `python3 main.py`
    
2.  Importer le flux dans Node-RED.
    
3.  Flasher l'ESP32 avec le code  `lora_wifi_v2`.
