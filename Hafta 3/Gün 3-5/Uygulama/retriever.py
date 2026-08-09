# -*- coding: utf-8 -*-
"""
retriever.py - Benzerlik Aramasi (Similarity Search) Modulu
=============================================================
Saf Python ve numpy kullanarak Kosinus Benzerligi hesaplar
ve en benzer metin parcalarini getirir.
Hazir kutuphane KULLANILMAZ - tamamen elle yazilmistir.
"""

import numpy as np
from embedder import get_embedding


def cosine_similarity(vec_a: np.ndarray, vec_b: np.ndarray) -> float:
    """
    Iki vektor arasindaki Kosinus Benzerligini hesaplar.

    Formul: cos(theta) = (A . B) / (||A|| * ||B||)

    - Sonuc -1 ile 1 arasinda bir deger doner.
    - 1'e yakin -> cok benzer
    - 0'a yakin -> iliskisiz
    - -1'e yakin -> zit anlamli

    Parametreler:
        vec_a: Ilk vektor (numpy array)
        vec_b: Ikinci vektor (numpy array)

    Dondurur:
        float: Kosinus benzerligi skoru
    """
    dot_product = np.dot(vec_a, vec_b)
    norm_a = np.linalg.norm(vec_a)
    norm_b = np.linalg.norm(vec_b)

    if norm_a == 0 or norm_b == 0:
        return 0.0

    return float(dot_product / (norm_a * norm_b))


def search_similar_chunks(
    query: str,
    chunks: list[str],
    chunk_embeddings: list[list[float]],
    top_k: int = 3,
) -> list[dict]:
    """
    Kullanici sorusunu vektore donusturur ve tum parcalarla
    kosinus benzerligini hesaplayarak en benzer top_k parcayi getirir.

    Parametreler:
        query:            Kullanicinin sorusu
        chunks:           Metin parcalarinin listesi
        chunk_embeddings: Parcalarin vektor temsilleri
        top_k:            Getirilecek en benzer parca sayisi

    Dondurur:
        list[dict]: Her eleman {"chunk": str, "score": float, "index": int}
    """
    query_text = query[:60] + "..." if len(query) > 60 else query
    print(f'[...] Soru vektorlestiriliyor: "{query_text}"')
    query_embedding = get_embedding(query)
    query_vec = np.array(query_embedding)

    results = []
    for i, emb in enumerate(chunk_embeddings):
        if len(emb) == 0:
            continue
        chunk_vec = np.array(emb)
        score = cosine_similarity(query_vec, chunk_vec)
        results.append({"chunk": chunks[i], "score": score, "index": i})

    results.sort(key=lambda x: x["score"], reverse=True)
    top_results = results[:top_k]

    print(f"[+] En benzer {len(top_results)} parca bulundu:")
    for r in top_results:
        preview = r["chunk"][:80].replace("\n", " ") + "..."
        print(f'    Parca #{r["index"]} | Skor: {r["score"]:.4f} | "{preview}"')

    return top_results
