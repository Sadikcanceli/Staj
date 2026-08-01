import os  # Klasör oluşturma işlemleri için yerleşik kütüphane
import requests
from bs4 import BeautifulSoup
import json

url = "http://quotes.toscrape.com/"
response = requests.get(url)

if response.status_code == 200:
    soup = BeautifulSoup(response.text, "html.parser")
    quotes = soup.find_all("div", class_="quote")
    
    data_list = []
    
    for quote in quotes:
        text = quote.find("span", class_="text").text
        author = quote.find("small", class_="author").text
        
        data_list.append({
            "soz": text,
            "yazar": author
        })
        
    # KRİTİK ADIM: "data" klasörü yoksa otomatik olarak oluşturuyoruz
    os.makedirs("data", exist_ok=True)
    
    # Dosya yolunu "data/sozler.json" olarak güncelledik
    with open("data/sozler.json", "w", encoding="utf-8") as f:
        json.dump(data_list, f, ensure_ascii=False, indent=4)
        
    print("İşlem tamam! Veriler 'data/sozler.json' dosyasına başarıyla kaydedildi.")
else:
    print(f"Hata! Siteye ulaşılamadı. Durum Kodu: {response.status_code}")