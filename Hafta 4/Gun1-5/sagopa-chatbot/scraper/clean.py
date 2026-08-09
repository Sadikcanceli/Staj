"""
lyrics.json dosyasındaki ham şarkı sözlerini temizler.
Genius metadata'sını, section header'larını ve gereksiz boşlukları kaldırır.
"""
import json
import re
import os

INPUT_FILE = os.path.join(os.path.dirname(__file__), "..", "data", "lyrics.json")
OUTPUT_FILE = os.path.join(os.path.dirname(__file__), "..", "data", "lyrics_temiz.json")


def sozleri_temizle(ham_metin):
    """Şarkı sözlerindeki gereksiz metadata ve etiketleri temizler."""
    if not ham_metin:
        return ""

    temiz = ham_metin

    # Genius header'larını temizle (ör: [\"366.Gün\" için şarkı sözleri])
    temiz = re.sub(r'\[".*?" için şarkı sözleri\]\s*', '', temiz)

    # Section etiketlerini temizle: [Verse 1], [Nakarat], [Köprü], [Giriş], [Çıkış] vb.
    temiz = re.sub(r'\[.*?\]\s*', '', temiz)

    # Contributors satırlarını temizle
    temiz = re.sub(r'^\d*\s*Contributors\n?', '', temiz, flags=re.MULTILINE | re.IGNORECASE)

    # Translations satırlarını temizle
    temiz = re.sub(r'^Translations\n?', '', temiz, flags=re.MULTILINE | re.IGNORECASE)

    # "...Lyrics" satırlarını temizle
    temiz = re.sub(r'^.*Lyrics\n?', '', temiz, flags=re.MULTILINE | re.IGNORECASE)

    # Embed satırlarını temizle
    temiz = re.sub(r'\d*Embed$', '', temiz, flags=re.MULTILINE | re.IGNORECASE)

    # Fazla boş satırları azalt (3+ → 2)
    temiz = re.sub(r'\n{3,}', '\n\n', temiz)

    # Satır başı/sonu boşlukları temizle
    temiz = re.sub(r'\r\n', '\n', temiz)

    return temiz.strip()


def main():
    with open(INPUT_FILE, "r", encoding="utf-8") as f:
        sarkilar = json.load(f)

    temiz_sarkilar = []

    for sarki in sarkilar:
        ham_soz = sarki.get("lyrics", "")

        if ham_soz == "Söz bulunamadı":
            continue

        temiz_metin = sozleri_temizle(ham_soz)

        if temiz_metin:
            sarki_kopya = sarki.copy()
            sarki_kopya["lyrics"] = temiz_metin
            temiz_sarkilar.append(sarki_kopya)

    with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
        json.dump(temiz_sarkilar, f, ensure_ascii=False, indent=4)

    print(f"Orijinal: {len(sarkilar)} şarkı")
    print(f"Temizlenmiş: {len(temiz_sarkilar)} şarkı")
    print(f"Çıkarılan: {len(sarkilar) - len(temiz_sarkilar)} şarkı")
    print(f"Kaydedildi: {os.path.abspath(OUTPUT_FILE)}")


if __name__ == "__main__":
    main()
