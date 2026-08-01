# -*- coding: utf-8 -*-
"""
embedder.py - Vektorlestirme (Embedding) Modulu
=================================================
Google Gemini Embedding API kullanarak metin parcalarinin
sayisal vektor temsillerini (embedding) alir.
Hazir kutuphane KULLANILMAZ - tamamen elle yazilmistir.
"""

import time
import requests
from config import GEMINI_EMBED_URL


def get_embedding(text: str) -> list[float]:
    """
    Google Gemini Embedding API kullanarak bir metin parcasinin
    sayisal vektor temsilini (embedding) alir.

    Parametreler:
        text: Vektorlestirilecek metin

    Dondurur:
        list[float]: Metnin vektor temsili
    """
    headers = {"Content-Type": "application/json"}
    payload = {"content": {"parts": [{"text": text}]}}

    response = requests.post(GEMINI_EMBED_URL, headers=headers, json=payload)

    if response.status_code != 200:
        raise Exception(
            f"Embedding API hatasi (HTTP {response.status_code}): "
            f"{response.text}"
        )

    result = response.json()
    return result["embedding"]["values"]


def embed_all_chunks(chunks: list[str]) -> list[list[float]]:
    """
    Tum metin parcalarini sirayla vektorlestirir.
    API rate limit'e takilmamak icin parcalar arasi kisa bekleme ekler.

    Parametreler:
        chunks: Metin parcalarinin listesi

    Dondurur:
        list[list[float]]: Her parcanin vektor temsili
    """
    embeddings = []
    total = len(chunks)

    print(f"\n[...] {total} parca vektorlestiriliyor...")

    for i, chunk in enumerate(chunks):
        try:
            emb = get_embedding(chunk)
            embeddings.append(emb)
            print(f"  [{i+1}/{total}] Vektorlestirildi ({len(emb)} boyut)")
        except Exception as e:
            print(f"  [{i+1}/{total}] HATA: {e}")
            embeddings.append([])

        # API rate limit koruma
        if i < total - 1:
            time.sleep(1.5)

    success = sum(1 for e in embeddings if len(e) > 0)
    print(f"[+] Vektorlestirme tamamlandi: {success}/{total} basarili\n")
    return embeddings
