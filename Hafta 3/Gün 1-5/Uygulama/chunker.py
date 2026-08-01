# -*- coding: utf-8 -*-
"""
chunker.py - Metin Parcalama (Chunking) Modulu
================================================
Metin dosyalarini yukler ve belirlenen boyut/ortusme ile parcalara ayirir.
Hazir kutuphane KULLANILMAZ - tamamen elle yazilmistir.
"""

import os


def load_text(file_path: str) -> str:
    """
    Bir metin dosyasini (.txt) yukler ve icerigini dondurur.

    Parametreler:
        file_path: Okunacak dosyanin yolu

    Dondurur:
        str: Dosya icerigi
    """
    if not os.path.exists(file_path):
        raise FileNotFoundError(f"Dosya bulunamadi: {file_path}")

    with open(file_path, "r", encoding="utf-8") as f:
        text = f.read()

    print(f"[+] Dosya yuklendi: {file_path} ({len(text)} karakter)")
    return text


def chunk_text(
    text: str, chunk_size: int = 500, overlap: int = 100
) -> list[str]:
    """
    Metni belirli boyut ve ortusme miktariyla parcalara ayirir.

    Parcalama Stratejisi:
    - Sabit boyutlu pencere ile ilerler (chunk_size kadar karakter).
    - Her yeni parca, oncekiyle 'overlap' kadar karakter paylasir.
    - Bu, baglam kaybini en aza indirir.

    Parametreler:
        text:       Parcalanacak ham metin
        chunk_size: Her parcanin maksimum karakter sayisi
        overlap:    Ardisik parcalar arasindaki ortusme miktari

    Dondurur:
        list[str]: Metin parcalarinin listesi
    """
    if not text.strip():
        return []

    chunks = []
    start = 0

    while start < len(text):
        end = start + chunk_size
        chunk = text[start:end]

        if chunk.strip():
            chunks.append(chunk.strip())

        start += chunk_size - overlap

    print(
        f"[+] Metin {len(chunks)} parcaya ayrildi "
        f"(boyut={chunk_size}, ortusme={overlap})"
    )
    return chunks
