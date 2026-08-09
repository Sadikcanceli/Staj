"""
chunks.json dosyasını okuyup MongoDB'ye embedding'lerle birlikte kaydeder.
Her chunk için embedding oluşturulur ve metadata ile birlikte saklanır.
"""
import json
import os
import sys
from pymongo import MongoClient

ana_dizin = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
if ana_dizin not in sys.path:
    sys.path.append(ana_dizin)

from embedding.embedding_model import Embedding

CHUNKS_FILE = os.path.join(ana_dizin, "data", "chunks.json")

# MongoDB bağlantısı
client = MongoClient("mongodb://localhost:27017/")
db = client["sagopa_chatbot"]
collection = db["vectors"]


def InsertDB(chunk):
    """Tek bir chunk'ı MongoDB'ye ekler."""
    doc = {
        "_id": chunk["id"],
        "song_id": chunk["song_id"],
        "title": chunk["title"],
        "text": chunk["text"],
        "embedding": Embedding(chunk["text"])
    }
    collection.replace_one({"_id": chunk["id"]}, doc, upsert=True)


def main():
    with open(CHUNKS_FILE, "r", encoding="utf-8") as f:
        chunklar = json.load(f)

    print(f"Toplam {len(chunklar)} chunk MongoDB'ye indekslenecek...")

    for i, chunk in enumerate(chunklar):
        InsertDB(chunk)
        if (i + 1) % 20 == 0:
            print(f"  {i + 1}/{len(chunklar)} chunk indekslendi...")

    print(f"Tamamlandı! {len(chunklar)} chunk MongoDB'ye kaydedildi.")
    print(f"Veritabanı: sagopa_chatbot / Collection: vectors")


if __name__ == "__main__":
    main()
