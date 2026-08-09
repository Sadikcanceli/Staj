"""
Genius API kullanarak Sagopa Kajmer'in tüm şarkı sözlerini çeker.
957 şarkı için tasarlanmıştır — ilerleme gösterir ve hatalara dayanıklıdır.
Mevcut sarkilar.txt dosyasının üzerine yazar.
"""
import lyricsgenius
import os
import sys
import time

# Windows konsol encoding düzeltmesi
import io
if sys.platform == "win32":
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')
    sys.stderr = io.TextIOWrapper(sys.stderr.buffer, encoding='utf-8', errors='replace')

# Proje kök dizini
PROJE_DIZIN = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
OUTPUT_FILE = os.path.join(PROJE_DIZIN, "sarkilar.txt")

# ============================================================
# Genius API Token
TOKEN = "FmqxFV7EMdibKF6eYoAppWo6mckotfFjFV50GGPV2-RPVOw76Zz_JHavx835GozA"
# ============================================================

# Toplam çekilecek şarkı sayısı
MAX_SONGS = 957


def main():
    print("=" * 60)
    print(f"🎤 Sagopa Kajmer — Eksik şarkılar çekiliyor (Hedef: {MAX_SONGS})...")
    print("=" * 60)

    # Mevcut şarkıları oku
    mevcut_sarkilar = set()
    if os.path.exists(OUTPUT_FILE):
        with open(OUTPUT_FILE, "r", encoding="utf-8") as f:
            for line in f:
                if line.startswith("--- ") and line.endswith(" ---\n"):
                    title = line[4:-5].strip()
                    mevcut_sarkilar.add(title)
    
    print(f"📂 Mevcut dosyada {len(mevcut_sarkilar)} şarkı bulundu.")
    print("⏳ Eksikler aranıyor (Düetler/Featler dahil)...")
    print("=" * 60)

    # Genius istemcisi
    genius = lyricsgenius.Genius(TOKEN)
    genius.timeout = 30
    genius.retries = 5
    genius.sleep_time = 0.5
    genius.remove_section_headers = False
    genius.excluded_terms = ["(Remix)", "(Live)", "(Instrumental)"]

    start_time = time.time()
    
    # include_features=True ile düetleri de getir
    sanatci = genius.search_artist(
        "Sagopa Kajmer",
        max_songs=MAX_SONGS,
        sort="title",
        get_full_info=False,
        include_features=True
    )

    if sanatci is None:
        print("❌ Sanatçı bulunamadı!")
        return

    toplam = len(sanatci.songs)
    print(f"\n✅ Toplam {toplam} şarkı listelendi.")

    # Sadece eksikleri indir ve dosyaya ekle
    yeni_eklenen = 0
    bos = 0

    with open(OUTPUT_FILE, "a", encoding="utf-8") as dosya:
        for i, sarki in enumerate(sanatci.songs):
            if sarki.title in mevcut_sarkilar:
                continue

            lyrics = sarki.lyrics if sarki.lyrics else ""
            if not lyrics or lyrics.strip() == "":
                bos += 1
                continue

            # Baştaki title textlerini temizle (lyricsgenius bazen başlığı sözün içine ekliyor)
            lyrics = lyrics.replace(sarki.title + " Lyrics", "").strip()

            dosya.write(f"--- {sarki.title} ---\n\n")
            dosya.write(lyrics + "\n\n\n")
            yeni_eklenen += 1
            mevcut_sarkilar.add(sarki.title)

            if yeni_eklenen % 20 == 0:
                print(f"  📥 {yeni_eklenen} yeni şarkı eklendi...")

    gecen_sure = time.time() - start_time
    dakika = int(gecen_sure // 60)
    saniye = int(gecen_sure % 60)

    print("\n" + "=" * 60)
    print(f"✅ Tamamlandı! ({dakika}dk {saniye}s)")
    print(f"  📝 {yeni_eklenen} YENİ şarkı dosyaya eklendi.")
    if bos > 0:
        print(f"  ⚠️  {bos} şarkının sözü bulunamadı.")
    print(f"  📁 Toplam indirilen şarkı: {len(mevcut_sarkilar)}")
    print(f"  📁 Dosya boyutu: {os.path.getsize(OUTPUT_FILE) / 1024:.0f} KB")
    print("=" * 60)
    print("\nŞimdi 'python main.py' ile pipeline'ı çalıştırabilirsiniz.")


if __name__ == "__main__":
    main()