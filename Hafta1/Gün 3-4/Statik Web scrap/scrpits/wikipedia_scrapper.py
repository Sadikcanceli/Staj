import os
import requests
from bs4 import BeautifulSoup
import json

url = "https://tr.wikipedia.org/wiki/Osmanl%C4%B1_%C4%B0mparatorlu%C4%9Fu"

headers = {
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
}

print("Wikipedia'ya bağlanılıyor...")
response = requests.get(url, headers=headers)

if response.status_code == 200:
    print("Bağlantı başarılı! Makale temizlenip çekiliyor...\n")
    
    soup = BeautifulSoup(response.text, "html.parser")
    
    baslik = soup.find("h1", id="firstHeading").text.strip()
    icerik_alani = soup.find("div", class_="mw-parser-output")
    
    # ---------------------------------------------------------
    # AGRESİF TEMİZLİK: Sadece infobox değil, yan menüler (sidebar), 
    # uyarı kutuları (ambox), gezinme kutuları (navbox) vb. her şeyi siliyoruz.
    istenmeyen_siniflar = [
        "infobox", "thumb", "metadata", "navbox", 
        "sidebar", "vertical-navbox", "ambox", "toccolours", "noprint"
    ]
    
    # Tüm bu sınıflara sahip tablo ve div'leri bulup yokediyoruz
    for istenmeyen_kutu in icerik_alani.find_all(["table", "div"], class_=istenmeyen_siniflar):
        istenmeyen_kutu.decompose()
        
    # Ekstra Temizlik: Bazen sayfada gizli CSS (<style>) etiketleri kalır, onları da uçuralım
    for style_etiketi in icerik_alani.find_all("style"):
        style_etiketi.decompose()
    # ---------------------------------------------------------
    
    paragraflar = icerik_alani.find_all("p")
    
    paragraf_listesi = []
    
    for p in paragraflar:
        # Metnin içindeki gereksiz notasyonları (örneğin [19][20] gibi kaynakça sayılarını) 
        # regex ile temizleyebilirsin ama şimdilik standart metni alıyoruz.
        paragraf_metni = p.text.strip()
        
        if len(paragraf_metni) > 0:
            paragraf_listesi.append(paragraf_metni)
    
    makale_verisi = {
        "baslik": baslik,
        "url": url,
        "paragraf_sayisi": len(paragraf_listesi),
        "icerik": paragraf_listesi 
    }
    
    os.makedirs("data", exist_ok=True)
    
    with open("data/osmanli_makalesi.json", "w", encoding="utf-8") as f:
        json.dump(makale_verisi, f, ensure_ascii=False, indent=4)
        
    print("İşlem tamam! Yan menüler ve tablolar temizlendi, saf metin 'data/osmanli_makalesi.json' dosyasına kaydedildi.")

else:
    print(f"Hata! Siteye ulaşılamadı. Durum Kodu: {response.status_code}")