"""
FastAPI sunucusu — Sagopa Kajmer RAG Chatbot API.
POST /api/v1/chat endpoint'i ile sohbet servisi sunar.
Frontend'i de statik dosya olarak sunarak tek port üzerinden çalışır.
"""
from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from fastapi.staticfiles import StaticFiles
from fastapi.responses import FileResponse, Response
import os
import sys

ana_dizin = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
if ana_dizin not in sys.path:
    sys.path.append(ana_dizin)

from api.schemas import ChatRequest, ChatResponse
from rag.generator import Generate
from rag.retriever import Retrieve

app = FastAPI(
    title="Sagopa Kajmer RAG Chatbot",
    description="Sagopa Kajmer personasıyla sohbet eden RAG tabanlı chatbot API'si",
    version="1.0.0"
)

# CORS — Frontend'in API'ye erişebilmesi için
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Frontend dizini
frontend_dir = os.path.join(ana_dizin, "frontend")


@app.get("/")
def root():
    """Ana sayfa — Frontend'i doğrudan sun."""
    return FileResponse(os.path.join(frontend_dir, "index.html"))


@app.get("/favicon.ico")
def favicon():
    """Tarayıcı favicon isteğini sessizce karşıla."""
    return Response(status_code=204)


@app.post("/api/v1/chat", response_model=ChatResponse)
def chat(request: ChatRequest):
    """Kullanıcı mesajına Sagopa Kajmer personasıyla cevap üretir."""
    try:
        result = Generate(request.message)

        # Chunk bilgilerini de ekle (frontend'de kaynak gösterimi için)
        chunks_data = Retrieve(request.message)

        contexts = []
        if "documents" in chunks_data and len(chunks_data["documents"]) > 0:
            docs = chunks_data["documents"][0]
            metas = chunks_data["metadatas"][0]
            for doc, meta in zip(docs, metas):
                contexts.append({
                    "text": doc,
                    "title": meta.get("title", "Bilinmeyen Şarkı")
                })

        return {
            "status": "success",
            "persona": "Sagopa Kajmer",
            "reply": result["reply"],
            "retrieved_context": result["retrieved_context"],
            "chunks_info": contexts
        }

    except Exception as e:
        raise HTTPException(
            status_code=500,
            detail=str(e)
        )


# Frontend statik dosyalarını sun (CSS, JS, vb.)
app.mount("/static", StaticFiles(directory=frontend_dir), name="static")
