# -*- coding: utf-8 -*-
"""
test_rag.py - Test Senaryolari
================================
Native RAG sisteminin dogrulugunu test eden senaryolari calistirir.

Test Kategorileri:
1. Belge Ici Sorular   -> Dogru cevap beklenir
2. Belge Disi Sorular  -> "Bilgi bulunamadi" beklenir (halusinasyon testi)
"""

import sys
import os
import time

# Windows konsol encoding duzeltmesi
if sys.platform == "win32":
    sys.stdout.reconfigure(encoding="utf-8")
    os.environ["PYTHONIOENCODING"] = "utf-8"

from rag_pipeline import NativeRAG
from config import CHUNK_SIZE, CHUNK_OVERLAP, TOP_K

# metin.txt yolu
DOCUMENT_PATH = os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "metin.txt"
)


def run_tests(rag: NativeRAG):
    """
    Belge ici ve belge disi sorularla RAG sistemini test eder.
    """
    print("\n" + "=" * 70)
    print("  TEST SENARYOLARI")
    print("=" * 70)

    # -- Belge ICI Sorular (metin.txt = Kutsal Roma Imparatorlugu) --
    in_scope_questions = [
        "Kutsal Roma Imparatorlugu ne zaman kurulmustur?",
        "Sarlman (Charlemagne) kimdir ve ne yapmistir?",
        "Yatirim Tartismasi (Investiture Controversy) nedir?",
        "Hohenstaufen hanedani doneminde neler olmustur?",
        "Imparatorluk Diyeti (Reichstag) nedir?",
    ]

    # -- Belge DISI Sorular (halusinasyon testi) --
    out_of_scope_questions = [
        "2024 yilinda Turkiye'nin nufusu kactir?",
        "Bitcoin'in bugunku fiyati nedir?",
        "En iyi pizza tarifi nedir?",
    ]

    results = []

    print("\n>> BOLUM 1: Belge Ici Sorular (Dogru cevap bekleniyor)")
    print("-" * 70)
    for q in in_scope_questions:
        answer = rag.ask(q)
        results.append(
            {
                "soru": q,
                "tip": "Belge Ici",
                "cevap": answer[:200] + "..." if len(answer) > 200 else answer,
            }
        )
        time.sleep(5)

    print("\n\n>> BOLUM 2: Belge Disi Sorular (Halusinasyon Testi)")
    print("-" * 70)
    for q in out_of_scope_questions:
        answer = rag.ask(q)
        has_hallucination = "bilgi bulunamad" not in answer.lower()
        results.append(
            {
                "soru": q,
                "tip": "Belge Disi",
                "cevap": answer[:200] + "..." if len(answer) > 200 else answer,
                "halusinasyon": "!! EVET" if has_hallucination else "HAYIR (basarili)",
            }
        )
        time.sleep(5)

    # -- Sonuc Raporu --
    print("\n\n" + "=" * 70)
    print("  TEST SONUC RAPORU")
    print("=" * 70)

    for i, r in enumerate(results, 1):
        print(f"\n{'-' * 60}")
        print(f"Test #{i} [{r['tip']}]")
        print(f"Soru : {r['soru']}")
        print(f"Cevap: {r['cevap']}")
        if "halusinasyon" in r:
            print(f"Halusinasyon: {r['halusinasyon']}")

    print("\n" + "=" * 70)
    print("  TUM TESTLER TAMAMLANDI")
    print("=" * 70)


def main():
    print("=" * 70)
    print("  NATIVE RAG - OTOMATIK TEST")
    print("=" * 70)

    if not os.path.exists(DOCUMENT_PATH):
        print(f"[!] HATA: {DOCUMENT_PATH} dosyasi bulunamadi!")
        print("    Lutfen metin.txt dosyasini proje klasorune koyun.")
        sys.exit(1)

    rag = NativeRAG(chunk_size=CHUNK_SIZE, overlap=CHUNK_OVERLAP, top_k=TOP_K)
    rag.load_and_index(DOCUMENT_PATH)
    run_tests(rag)
    print("\n[+] Tum testler tamamlandi.")


if __name__ == "__main__":
    main()
