import pandas as pd
import os

#Fonction pour savoir si c'est une vraie borne ou un mobile
def verif_mac_fixe(mac):
    try:
        premier_bout = int(mac.split(':')[0], 16) # On prend le premier bout de la MAC (ex: "AA") et on le convertit en chiffre
                                                  # Si le bit LAA est à 0, c'est une borne fixe (adresse universelle)
        return (premier_bout & 2) == 0
    except:
        return False

def nettoyer_donnees_wifi(entree, sortie):
    if not os.path.exists(entree):
        print("Erreur : Le fichier raw_wifi.csv est absent")
        return

    df = pd.read_csv(entree) # Chargement de la base WiGLE
    total_depart = len(df)

    df = df[df['Adresse MAC (BSSID)'].apply(verif_mac_fixe)]  # 1. On applique le filtre sur les adresses MAC
    trucs_a_virer = [                                         # 2. Liste de mots-clés pour virer les smartphones et les voitures
        'iPhone', 'Android', 'Galaxy', 'Huawei', 'Smartphone',
        'Audi', 'BMW', 'Toyota', 'Mercedes',
        'ESP32', 'HP-', 'DESKTOP-', 'LAPTOP-', 'hotspot'
    ]
    pattern = '|'.join(trucs_a_virer)
    df = df[~df['Nom du réseau (SSID)'].str.contains(pattern, na=False, case=False)]

    df = df.dropna(subset=['Nom du réseau (SSID)', 'Latitude', 'Longitude']) # 3. On vire les lignes vides (sans nom ou sans position)
    
    colonnes_utiles = ['Nom du réseau (SSID)', 'Adresse MAC (BSSID)', 'Latitude', 'Longitude']
    df = df[colonnes_utiles]

    df = df.drop_duplicates(subset=['Adresse MAC (BSSID)'])  # 4. On supprime les doublons (une MAC ne doit apparaitre qu'une fois)

    df.to_csv(sortie, index=False) # Sauvegarde du nouveau fichier 
    
    print("Nettoyage fini !")
    print("Nombre de bornes gardees :", len(df), "sur", total_depart)

if __name__ == "__main__":
    nettoyer_donnees_wifi('raw_wifi.csv', 'filtered_wifi.csv')
