"""
MongoDB'den sorguya en benzer chunk'ları getirir (cosine similarity).
Embedding'ler normalize edildiği için dot product = cosine similarity.
"""
import os
import sys
import numpy as np
from pymongo import MongoClient

ana_dizin = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
if ana_dizin not in sys.path:
    sys.path.append(ana_dizin)

from embedding.embedding_model import QueryEmbedding

# MongoDB bağlantısı
client = MongoClient("mongodb://localhost:27017/")
db = client["sagopa_chatbot"]
collection = db["vectors"]


def Retrieve(query, top_k=3):
    """Sorguya en benzer top_k chunk'ı MongoDB'den getirir."""
    query_embedding = np.array(QueryEmbedding(query))

    # Tüm dokümanları çek
    tum_docslar = list(collection.find({}, {"_id": 1, "song_id": 1, "title": 1, "text": 1, "embedding": 1}))

    # Cosine similarity hesapla (embedding'ler normalize, dot product yeterli)
    skorlar = []
    for doc in tum_docslar:
        doc_embedding = np.array(doc["embedding"])
        skor = np.dot(query_embedding, doc_embedding)
        skorlar.append((skor, doc))

    # En yüksek skorlu top_k chunk
    skorlar.sort(key=lambda x: x[0], reverse=True)
    top_results = skorlar[:top_k]

    # ChromaDB formatıyla uyumlu çıktı (generator.py ile uyum için)
    results = {
        "documents": [[r[1]["text"] for r in top_results]],
        "metadatas": [[{"song_id": r[1]["song_id"], "title": r[1]["title"]} for r in top_results]],
        "ids": [[r[1]["_id"] for r in top_results]]
    }

    return results
