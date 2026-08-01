# -*- coding: utf-8 -*-
"""
rag_pipeline.py - Native RAG Hatti (Pipeline) Modulu
======================================================
Tum bilesenler (chunker, embedder, retriever, generator) burada
birlestirilerek tek bir RAG sinifinda sunulur.
Hazir kutuphane KULLANILMAZ - tamamen elle yazilmistir.
"""

from config import CHUNK_SIZE, CHUNK_OVERLAP, TOP_K
from chunker import load_text, chunk_text
from embedder import embed_all_chunks
from retriever import search_similar_chunks
from generator import build_rag_prompt, generate_answer


class NativeRAG:
    """
    Sifirdan yazilmis Native RAG (Retrieval-Augmented Generation) sistemi.

    Hicbir hazir RAG framework'u kullanmaz. Tum bilesenler elle yazilmistir:
    - Parcalama  (chunker.py)
    - Vektorlestirme (embedder.py  - Google Gemini API)
    - Kosinus Benzerligi (retriever.py - numpy)
    - Uretim (generator.py - Google Gemini API)
    """

    def __init__(
        self,
        chunk_size: int = CHUNK_SIZE,
        overlap: int = CHUNK_OVERLAP,
        top_k: int = TOP_K,
    ):
        self.chunk_size = chunk_size
        self.overlap = overlap
        self.top_k = top_k
        self.chunks: list[str] = []
        self.embeddings: list[list[float]] = []
        self.source_file: str = ""

    def load_and_index(self, file_path: str):
        """
        Bir metin dosyasini yukler, parcalar ve tum parcalari vektorlestirir.
        Bu metot, RAG hattinin 'indeksleme' asamasidir.
        """
        print("=" * 70)
        print("  NATIVE RAG - INDEKSLEME ASAMASI")
        print("=" * 70)

        self.source_file = file_path

        # 1. Metin yukleme
        text = load_text(file_path)

        # 2. Parcalama
        self.chunks = chunk_text(text, self.chunk_size, self.overlap)

        if not self.chunks:
            print("[!] Parcalama sonucu bos! Dosya icerigini kontrol edin.")
            return

        # 3. Vektorlestirme
        self.embeddings = embed_all_chunks(self.chunks)

        print("=" * 70)
        print("  INDEKSLEME TAMAMLANDI")
        print(f"  Toplam parca: {len(self.chunks)}")
        print(f"  Kaynak dosya: {self.source_file}")
        print("=" * 70)

    def ask(self, query: str) -> str:
        """
        Kullanicidan bir soru alir ve RAG hattini calistirarak cevap dondurur.

        RAG Hatti:
        1. Soruyu vektorlestir
        2. En benzer parcalari bul (Cosine Similarity)
        3. Baglam + soru ile istem olustur
        4. LLM'den cevap uret
        """
        if not self.chunks or not self.embeddings:
            return "Hata: Once load_and_index() ile bir belge yukleyin."

        print("\n" + "-" * 70)
        print(f"  SORU: {query}")
        print("-" * 70)

        # Adim 1-2: Benzerlik aramasi
        similar_chunks = search_similar_chunks(
            query, self.chunks, self.embeddings, self.top_k
        )

        if not similar_chunks:
            return "Bilgi bulunamadi: Benzer parca bulunamadi."

        # Adim 3: Istem olusturma
        prompt = build_rag_prompt(query, similar_chunks)

        # Adim 4: Cevap uretme
        print("\n[...] Cevap uretiliyor (Gemini API)...")
        answer = generate_answer(prompt)

        print(f"\n[+] CEVAP:\n{answer}")
        return answer
