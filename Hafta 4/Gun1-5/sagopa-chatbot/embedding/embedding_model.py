"""
Multilingual E5 embedding modeli ile metin vektörleri oluşturur.
Passage ve Query embedding'leri ayrı prefix'lerle yapılır.
"""
import os
import warnings

# HuggingFace uyarısını sustur
os.environ["HF_HUB_DISABLE_TELEMETRY"] = "1"
warnings.filterwarnings("ignore", message=".*unauthenticated.*")

from sentence_transformers import SentenceTransformer

# Multilingual E5 modeli — Türkçe için iyi performans gösterir
model = SentenceTransformer(
    "intfloat/multilingual-e5-base",
    device="cpu",
    cache_folder="./ai_models"
)


def Embedding(text):
    """Passage (doküman) embedding'i oluşturur."""
    embedding = model.encode(
        "passage: " + text,
        normalize_embeddings=True
    )
    return embedding.tolist()


def QueryEmbedding(text):
    """Query (soru) embedding'i oluşturur."""
    embedding = model.encode(
        "query: " + text,
        normalize_embeddings=True
    )
    return embedding.tolist()
