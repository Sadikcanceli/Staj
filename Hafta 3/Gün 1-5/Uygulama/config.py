# -*- coding: utf-8 -*-
"""
config.py - Yapilandirma Dosyasi
=================================
API anahtarlari, model adlari ve tum parametreler burada tanimlanir.
"""

# Google Gemini API Anahtari
GEMINI_API_KEY = ""

# Model isimleri
EMBEDDING_MODEL = "gemini-embedding-001"
GENERATION_MODEL = "gemini-flash-lite-latest"

# API URL'leri
GEMINI_EMBED_URL = (
    f"https://generativelanguage.googleapis.com/v1beta/models/{EMBEDDING_MODEL}"
    f":embedContent?key={GEMINI_API_KEY}"
)
GEMINI_GENERATE_URL = (
    f"https://generativelanguage.googleapis.com/v1beta/models/{GENERATION_MODEL}"
    f":generateContent?key={GEMINI_API_KEY}"
)

# Chunking parametreleri
CHUNK_SIZE = 500       # Parca boyutu (karakter sayisi)
CHUNK_OVERLAP = 100    # Ortusme miktari (karakter sayisi)

# Arama parametreleri
TOP_K = 3              # En benzer kac parca getirilecek
