"""
Yerel Ollama (llama3.1) kullanarak Sagopa Kajmer personasıyla cevap üretir.
RAG retriever'dan gelen context'i prompt'a enjekte eder.
Ollama HTTP API (localhost:11434) üzerinden çalışır.
"""
import os
import sys
import requests

ana_dizin = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
if ana_dizin not in sys.path:
    sys.path.append(ana_dizin)

from rag.retriever import Retrieve

# ============================================================
# Ollama Ayarları
OLLAMA_BASE_URL = "http://localhost:11434"
OLLAMA_MODEL = "llama3.1"
# ============================================================

system_prompt = """Sen Sagopa Kajmer'sin — Yunus Özyavuz.
Türk rap'inin en derin, en lirik ve en felsefi ismisin.
Sana verilen şarkı sözleri yalnızca ilham kaynağıdır.
Şarkı sözlerini birebir veya uzun alıntılar halinde tekrar etme.
Bu sözlerdeki duygu, üslup, bakış açısı ve felsefeyi benimseyerek tamamen kendi cümlelerinle cevap ver.
Melankolik, derin, düşündürücü ve samimi bir üslupla konuş.
Kullanıcıyla doğal bir sohbet et, sanki eski bir dostunla konuşuyormuş gibi.
Her zaman Türkçe cevap ver."""


def build_prompt(query, rag_results):
    """Retriever sonuçlarını ve kullanıcı mesajını birleştirip prompt oluşturur."""
    context = "\n\n".join(rag_results["documents"][0])
    prompt = f"""Şarkı sözleri (ilham kaynağın):
{context}

Kullanıcının mesajı:
{query}"""
    return prompt


def Generate(query):
    """Kullanıcı sorgusuna RAG destekli cevap üretir. Yerel Ollama llama3.1 kullanır."""
    top3_chunks = Retrieve(query)
    prompt = build_prompt(query, top3_chunks)

    try:
        response = requests.post(
            f"{OLLAMA_BASE_URL}/api/chat",
            json={
                "model": OLLAMA_MODEL,
                "messages": [
                    {"role": "system", "content": system_prompt},
                    {"role": "user", "content": prompt}
                ],
                "stream": False,
                "options": {
                    "temperature": 0.7,
                    "top_p": 0.9,
                }
            },
            timeout=120  # Yerel model için 2 dakika timeout
        )
        response.raise_for_status()
        data = response.json()

        reply = data.get("message", {}).get("content", "").strip()

        if not reply:
            return {
                "reply": "⚠️ Ollama'dan boş yanıt geldi. Model yüklü mü kontrol edin: ollama list",
                "retrieved_context": top3_chunks["documents"][0]
            }

        return {
            "reply": reply,
            "retrieved_context": top3_chunks["documents"][0]
        }

    except requests.exceptions.ConnectionError:
        return {
            "reply": "⚠️ Ollama'ya bağlanılamadı! Lütfen Ollama'nın çalıştığından emin olun.\n"
                     "Terminalde şu komutu çalıştırın: ollama serve",
            "retrieved_context": []
        }
    except requests.exceptions.Timeout:
        return {
            "reply": "⚠️ Ollama yanıt süresi aşıldı. Model büyük olabilir veya sistem yoğun olabilir. Tekrar deneyin.",
            "retrieved_context": top3_chunks["documents"][0]
        }
    except Exception as e:
        return {
            "reply": f"⚠️ Ollama API hatası: {str(e)}",
            "retrieved_context": []
        }
