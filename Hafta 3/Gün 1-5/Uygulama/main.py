# -*- coding: utf-8 -*-
"""
main.py - Ana Program (Interaktif Soru-Cevap)
===============================================
Kullanicinin metin.txt uzerinden serbest soru sorabildigi
interaktif mod.

Kullanim:
    python main.py
"""

import sys
import os

# Windows konsol encoding duzeltmesi
if sys.platform == "win32":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stdin.reconfigure(encoding="utf-8")
    os.environ["PYTHONIOENCODING"] = "utf-8"

from rag_pipeline import NativeRAG
from config import CHUNK_SIZE, CHUNK_OVERLAP, TOP_K

# metin.txt yolu
DOCUMENT_PATH = os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "metin.txt"
)


def main():
    print("""
======================================================================
       NATIVE RAG SISTEMI - Interaktif Soru-Cevap
======================================================================
  Hazir kutuphane kullanmadan sifirdan yazilmis RAG uygulamasi
  * Parcalama  (chunker.py)
  * Vektorlestirme (embedder.py  - Google Gemini Embedding API)
  * Kosinus Benzerligi (retriever.py - numpy)
  * Uretim (generator.py - Google Gemini Generation API)
======================================================================
    """)

    if not os.path.exists(DOCUMENT_PATH):
        print(f"[!] HATA: {DOCUMENT_PATH} dosyasi bulunamadi!")
        print("    Lutfen metin.txt dosyasini proje klasorune koyun.")
        sys.exit(1)

    # RAG sistemini olustur ve indeksle
    rag = NativeRAG(chunk_size=CHUNK_SIZE, overlap=CHUNK_OVERLAP, top_k=TOP_K)
    rag.load_and_index(DOCUMENT_PATH)

    # Interaktif mod
    print("\n" + "=" * 70)
    print("  INTERAKTIF SORU-CEVAP MODU")
    print('  Cikmak icin "cikis" veya "exit" yazin.')
    print("=" * 70)

    while True:
        print()
        try:
            query = input(">> Sorunuz: ").strip()
        except (EOFError, KeyboardInterrupt):
            print("\n[+] Program sonlandiriliyor.")
            break

        if not query:
            print("Lutfen bir soru yazin.")
            continue

        if query.lower() in ["cikis", "exit", "quit", "q"]:
            print("\n[+] Program sonlandiriliyor. Iyi gunler!")
            break

        answer = rag.ask(query)
        print(f"\nCEVAP:\n{answer}")


if __name__ == "__main__":
    main()
