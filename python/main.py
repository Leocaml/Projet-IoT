from fastapi import FastAPI, HTTPException, Request
import pandas as pd

app = FastAPI()

# Chargement de la base
try:
    db = pd.read_csv('dataset/dataset_tp.csv')
    # On nettoie les noms de colonnes au cas où il y aurait des espaces cachés
    db.columns = db.columns.str.strip()
    # On prépare la colonne MAC en MAJUSCULES pour la comparaison
    db['Adresse MAC (BSSID)'] = db['Adresse MAC (BSSID)'].astype(str).str.upper().str.strip()
    print(f"✅ Base de données chargée : {len(db)} points d'accès.")
except Exception as e:
    print(f"❌ Erreur CSV : {e}")

@app.post("/calculer-position")
async def calculer(request: Request):
    data = await request.json()
    
    A = -45  
    n = 3.5  
    total_lat, total_lon, total_weight = 0, 0, 0
    found_any = False
    
    # On s'assure que data est une liste
    if not isinstance(data, list):
        data = [data]

    for ap in data:
        # On récupère la MAC et on la met en MAJUSCULES pour matcher la base
        mac_cherchee = str(ap.get('mac', '')).upper().strip()
        rssi = ap.get('rssi', -100)
        
        # Comparaison exacte
        match = db[db['Adresse MAC (BSSID)'] == mac_cherchee]
        
        if not match.empty:
            found_any = True
            dist = 10**((A - rssi) / (10 * n))
            weight = 1 / (dist**2)
            
            total_lat += match.iloc[0]['Latitude'] * weight
            total_lon += match.iloc[0]['Longitude'] * weight
            total_weight += weight
            
    if found_any and total_weight > 0:
        res = {
            "lat": total_lat / total_weight,
            "lon": total_lon / total_weight,
            "name": "Ma Position",
            "icon": "fa-crosshairs",
            "color": "red"
        }
        print(f"📍 Succès ! MAC trouvée. Position : {res['lat']}, {res['lon']}")
        return res
    
    print(f"⚠️ Aucune correspondance pour les MAC : {[ap.get('mac') for ap in data]}")
    raise HTTPException(status_code=404, detail="Aucune borne trouvée dans la base")

if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="127.0.0.1", port=8000)