"""
Temizlenmiş şarkı sözlerini sabit boyutlu chunk'lara böler.
Overlap ile bağlamsal bütünlüğü korur.
"""
import json
import os

CHUNK_SIZE = 10   # Her chunk'taki satır sayısı
OVERLAP = 2       # Chunk'lar arası örtüşen satır sayısı

INPUT_FILE = os.path.join(os.path.dirname(__file__), "..", "data", "lyrics_temiz.json")
OUTPUT_FILE = os.path.join(os.path.dirname(__file__), "..", "data", "chunks.json")


def chunk_sarkilar(input_path, output_path, chunk_size=CHUNK_SIZE, overlap=OVERLAP):
    """Şarkı sözlerini chunk'lara böler ve JSON olarak kaydeder."""
    with open(input_path, "r", encoding="utf-8") as f:
        sarkilar = json.load(f)

    tum_chunklar = []

    for i, sarki in enumerate(sarkilar):
        n = 0
        satirlar = sarki["lyrics"].split('\n')
        chunk = []
        
        for satir in satirlar:
            satir = satir.strip()
            if satir:
                chunk.append(satir)

                if len(chunk) == chunk_size:
                    json_data = {
                        "id": f"{i}_{n}",
                        "song_id": i,
                        "title": sarki["title"],
                        "text": "\n".join(chunk)
                    }
                    tum_chunklar.append(json_data)

                    overlap_elemanlar = chunk[-overlap:]
                    chunk = overlap_elemanlar.copy()
                    n += 1

        # Son kalan chunk (overlap'ten büyükse)
        if len(chunk) > overlap:
            json_data = {
                "id": f"{i}_{n}",
                "song_id": i,
                "title": sarki["title"],
                "text": "\n".join(chunk)
            }
            tum_chunklar.append(json_data)

    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(tum_chunklar, f, ensure_ascii=False, indent=4)

    print(f"Toplam {len(tum_chunklar)} chunk oluşturuldu.")
    print(f"Kaydedildi: {os.path.abspath(output_path)}")


def main():
    os.makedirs(os.path.dirname(OUTPUT_FILE), exist_ok=True)
    chunk_sarkilar(INPUT_FILE, OUTPUT_FILE)


if __name__ == "__main__":
    main()
