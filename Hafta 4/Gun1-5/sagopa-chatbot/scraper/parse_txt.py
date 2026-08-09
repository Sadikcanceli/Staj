"""
sarkilar.txt dosyasını parse edip lyrics.json formatına dönüştürür.
Format: --- Şarkı Adı --- pattern'ına göre ayrıştırma yapar.
"""
import json
import os
import re

INPUT_FILE = os.path.join(os.path.dirname(__file__), "..", "sarkilar.txt")
OUTPUT_FILE = os.path.join(os.path.dirname(__file__), "..", "data", "lyrics.json")


def parse_sarkilar(dosya_yolu):
    """sarkilar.txt dosyasını okuyup şarkı listesine dönüştürür."""
    with open(dosya_yolu, "r", encoding="utf-8") as f:
        icerik = f.read()

    # --- Şarkı Adı --- pattern'ına göre böl
    parca_pattern = r"---\s*(.+?)\s*---"
    parcalar = re.split(parca_pattern, icerik)

    sarkilar = []
    sarki_id = 0

    # parcalar[0] boş olur (ilk --- öncesi), sonra [baslik, icerik, baslik, icerik, ...]
    for i in range(1, len(parcalar), 2):
        baslik = parcalar[i].strip()
        sozler = parcalar[i + 1].strip() if i + 1 < len(parcalar) else ""

        if sozler:
            sarkilar.append({
                "id": sarki_id,
                "title": baslik,
                "lyrics": sozler
            })
            sarki_id += 1

    return sarkilar


def main():
    # Çıktı klasörünü oluştur
    os.makedirs(os.path.dirname(OUTPUT_FILE), exist_ok=True)

    print(f"Dosya okunuyor: {os.path.abspath(INPUT_FILE)}")
    sarkilar = parse_sarkilar(INPUT_FILE)
    print(f"Toplam {len(sarkilar)} şarkı bulundu.")

    with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
        json.dump(sarkilar, f, ensure_ascii=False, indent=4)

    print(f"lyrics.json kaydedildi: {os.path.abspath(OUTPUT_FILE)}")


if __name__ == "__main__":
    main()
