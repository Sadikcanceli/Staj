import os  # Klasör oluşturma işlemleri için yerleşik kütüphane
import requests
from bs4 import BeautifulSoup
import json

url = "https://www.hurriyet.com.tr/"

headers = {
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
}

response = requests.get(url, headers=headers)

if response.status_code == 200:
    soup = BeautifulSoup(response.text, "html.parser")
    
    sicak_gundem_bolumu = soup.find("section", class_="hot-agenda")
    
    if sicak_gundem_bolumu:
        mansetler = sicak_gundem_bolumu.find_all("a", class_="hot-agenda--link")
        haber_listesi = []
        
        for manset in mansetler:
            baslik = manset.get("title")
            link = manset.get("href")
            
            if baslik and link:
                if not link.startswith("http"):
                    link = "https://www.hurriyet.com.tr" + link
                
                haber_listesi.append({
                    "baslik": baslik,
                    "url": link
                })

        # KRİTİK ADIM: "data" klasörü yoksa otomatik olarak oluşturuyoruz
        os.makedirs("data", exist_ok=True)

        # Dosya yolunu "data/hurriyet_tepe_mansetler.json" olarak güncelledik
        with open("data/hurriyet_tepe_mansetler.json", "w", encoding="utf-8") as f:
            json.dump(haber_listesi, f, ensure_ascii=False, indent=4)
            
        print(f"İşlem tamam! {len(haber_listesi)} adet tepe manşet 'data/hurriyet_tepe_mansetler.json' dosyasına kaydedildi.")
    else:
        print("Sitede 'hot-agenda' bölümü bulunamadı.")
else:
    print(f"Hata! Siteye ulaşılamadı. Durum Kodu: {response.status_code}")