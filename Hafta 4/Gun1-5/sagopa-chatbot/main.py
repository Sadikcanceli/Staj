"""
Sagopa Kajmer RAG Persona Chatbot — Ana Çalıştırma Dosyası
Tüm pipeline'ı sırasıyla çalıştırır:
  1. sarkilar.txt → lyrics.json (parse)
  2. lyrics.json → lyrics_temiz.json (temizleme)
  3. lyrics_temiz.json → chunks.json (chunking)
  4. chunks.json → MongoDB (embedding + indeksleme)
  5. FastAPI sunucusunu başlatır
"""
import os
import sys
import json
import webbrowser
import threading
import io

# Windows konsol encoding düzeltmesi
if sys.platform == "win32":
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')
    sys.stderr = io.TextIOWrapper(sys.stderr.buffer, encoding='utf-8', errors='replace')

# Proje kök dizinini ayarla
PROJE_DIZIN = os.path.dirname(os.path.abspath(__file__))
os.chdir(PROJE_DIZIN)

if PROJE_DIZIN not in sys.path:
    sys.path.insert(0, PROJE_DIZIN)


def adim1_parse():
    """sarkilar.txt → data/lyrics.json"""
    print("\n" + "=" * 60)
    print("📝 ADIM 1: Şarkı sözleri parse ediliyor...")
    print("=" * 60)

    from scraper.parse_txt import parse_sarkilar

    input_file = os.path.join(PROJE_DIZIN, "sarkilar.txt")
    output_file = os.path.join(PROJE_DIZIN, "data", "lyrics.json")
    os.makedirs(os.path.dirname(output_file), exist_ok=True)

    sarkilar = parse_sarkilar(input_file)

    with open(output_file, "w", encoding="utf-8") as f:
        json.dump(sarkilar, f, ensure_ascii=False, indent=4)

    print(f"  ✅ {len(sarkilar)} şarkı parse edildi → data/lyrics.json")
    return len(sarkilar)


def adim2_temizle():
    """data/lyrics.json → data/lyrics_temiz.json"""
    print("\n" + "=" * 60)
    print("🧹 ADIM 2: Şarkı sözleri temizleniyor...")
    print("=" * 60)

    from scraper.clean import sozleri_temizle

    input_file = os.path.join(PROJE_DIZIN, "data", "lyrics.json")
    output_file = os.path.join(PROJE_DIZIN, "data", "lyrics_temiz.json")

    with open(input_file, "r", encoding="utf-8") as f:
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

    with open(output_file, "w", encoding="utf-8") as f:
        json.dump(temiz_sarkilar, f, ensure_ascii=False, indent=4)

    print(f"  ✅ {len(temiz_sarkilar)} şarkı temizlendi → data/lyrics_temiz.json")
    return len(temiz_sarkilar)


def adim3_chunk():
    """data/lyrics_temiz.json → data/chunks.json"""
    print("\n" + "=" * 60)
    print("✂️  ADIM 3: Chunk'lara ayrılıyor...")
    print("=" * 60)

    from chunking.chunk import chunk_sarkilar

    input_file = os.path.join(PROJE_DIZIN, "data", "lyrics_temiz.json")
    output_file = os.path.join(PROJE_DIZIN, "data", "chunks.json")

    chunk_sarkilar(input_file, output_file)

    with open(output_file, "r", encoding="utf-8") as f:
        chunklar = json.load(f)

    print(f"  ✅ {len(chunklar)} chunk oluşturuldu → data/chunks.json")
    return len(chunklar)


def adim4_embedding():
    """data/chunks.json → MongoDB (embedding + kayıt)"""
    print("\n" + "=" * 60)
    print("🧠 ADIM 4: Embedding + MongoDB indeksleme...")
    print("=" * 60)

    from pymongo import MongoClient
    from embedding.embedding_model import Embedding

    client = MongoClient("mongodb://localhost:27017/")
    db = client["sagopa_chatbot"]
    collection = db["vectors"]

    # Eğer veriler zaten varsa atla
    if collection.count_documents({}) > 0:
        print(f"  ⏭️  MongoDB'de zaten {collection.count_documents({})} kayıt var, bu adım atlanıyor.")
        print("  (Sıfırdan oluşturmak için: db.vectors.drop() çalıştır)")
        return

    chunks_file = os.path.join(PROJE_DIZIN, "data", "chunks.json")

    with open(chunks_file, "r", encoding="utf-8") as f:
        chunklar = json.load(f)

    print(f"  {len(chunklar)} chunk embedding'leniyor...")

    for i, chunk in enumerate(chunklar):
        doc = {
            "_id": chunk["id"],
            "song_id": chunk["song_id"],
            "title": chunk["title"],
            "text": chunk["text"],
            "embedding": Embedding(chunk["text"])
        }
        collection.replace_one({"_id": chunk["id"]}, doc, upsert=True)

        if (i + 1) % 50 == 0 or (i + 1) == len(chunklar):
            print(f"  📊 {i + 1}/{len(chunklar)} chunk indekslendi...")

    print(f"  ✅ {len(chunklar)} chunk MongoDB'ye kaydedildi")


def adim5_api():
    """FastAPI sunucusunu başlatır."""
    print("\n" + "=" * 60)
    print("🚀 ADIM 5: FastAPI sunucusu başlatılıyor...")
    print("=" * 60)
    print("  📡 API adresi: http://localhost:8000")
    print("  📖 Swagger UI: http://localhost:8000/docs")
    print("  💬 Frontend:   http://localhost:8000")
    print("  ⛔ Durdurmak:  Ctrl+C")
    print("=" * 60 + "\n")

    # Tarayıcıyı 2 saniye sonra otomatik aç
    def open_browser():
        import time
        time.sleep(2)
        webbrowser.open("http://localhost:8000")
    threading.Thread(target=open_browser, daemon=True).start()

    import uvicorn
    uvicorn.run("api.main:app", host="0.0.0.0", port=8000)


def main():
    print("🎤 Sagopa Kajmer RAG Persona Chatbot")
    print("=" * 60)

    # Adım 1-3: Veri pipeline
    adim1_parse()
    adim2_temizle()
    adim3_chunk()

    # Adım 4: Embedding + MongoDB
    adim4_embedding()

    # Adım 5: API başlat
    adim5_api()


if __name__ == "__main__":
    main()

