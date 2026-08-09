# 🎤 Sagopa Kajmer RAG Persona Chatbot

Sagopa Kajmer'in şarkı sözlerini kullanarak, onun üslubu ve felsefesiyle sohbet eden bir **RAG (Retrieval-Augmented Generation)** chatbot projesidir. Yerel **Ollama (llama3.1)** modeli ile tamamen offline çalışır.

---

## 📁 Proje Yapısı

```
sagopa-chatbot/
├── main.py                    # 🚀 Ana çalıştırma dosyası (tüm pipeline)
├── README.md                  # Proje dokümantasyonu
├── requirements.txt           # Python bağımlılıkları
├── .gitignore                 # Git hariç tutulan dosyalar
├── sarkilar.txt               # Ham şarkı sözleri verisi
│
├── scraper/                   # Veri toplama ve işleme
│   ├── geniusap.py            # Genius API ile şarkı sözü çekme
│   ├── parse_txt.py           # sarkilar.txt → lyrics.json
│   └── clean.py               # lyrics.json → lyrics_temiz.json
│
├── chunking/                  # Metin parçalama
│   └── chunk.py               # lyrics_temiz.json → chunks.json
│
├── data/                      # Pipeline tarafından üretilen veriler
│   ├── lyrics.json            # Parse edilmiş şarkılar
│   ├── lyrics_temiz.json      # Temizlenmiş şarkılar
│   └── chunks.json            # Chunk'lanmış veriler
│
├── embedding/                 # Vektör oluşturma
│   ├── __init__.py
│   ├── embedding_model.py     # Multilingual E5 embedding modeli
│   └── build_vector_db.py     # MongoDB'ye indeksleme (standalone)
│
├── rag/                       # RAG mimarisi
│   ├── __init__.py
│   ├── retriever.py           # MongoDB'den benzer chunk'ları getirme
│   └── generator.py           # Ollama (llama3.1) ile persona cevap üretme
│
├── api/                       # FastAPI sunucusu
│   ├── __init__.py
│   ├── main.py                # API endpoint'leri + statik dosya sunumu
│   └── schemas.py             # Pydantic istek/yanıt modelleri
│
├── frontend/                  # Web arayüzü
│   ├── index.html             # Chat sayfası
│   ├── style.css              # Premium dark tema
│   └── app.js                 # Chat mantığı (JS)
│
└── ai_models/                 # Embedding modeli cache (.gitignore'da)
```

---

## ⚙️ Gereksinimler

| Araç | Açıklama |
|------|----------|
| **Python 3.10+** | Proje dili |
| **MongoDB** | Vektör veritabanı (`localhost:27017`) |
| **Ollama** | Yerel LLM çalıştırıcısı |
| **llama3.1** | Ollama üzerinden indirilen model |

---

## 🛠️ Kurulum

### 1. Python Bağımlılıklarını Yükle

```bash
pip install -r requirements.txt
```

### 2. MongoDB'yi Başlat

```bash
# Windows
net start MongoDB

# WSL / Linux
sudo systemctl start mongod
```

### 3. Ollama'yı Kur ve Modeli İndir

[Ollama](https://ollama.com) indirip kur, ardından:

```bash
ollama pull llama3.1
```

Modelin indiğini doğrula:

```bash
ollama list
```

> `llama3.1:latest` listede görünmelidir.

### 4. GPU / CPU Ayarı (Opsiyonel)

Embedding modeli varsayılan olarak CPU'da çalışır. CUDA destekli GPU varsa `embedding/embedding_model.py` dosyasında:

```python
device="cuda"  # GPU varsa
device="cpu"   # GPU yoksa (varsayılan)
```

---

## 🚀 Çalıştırma

**Tek komut, her şeyi yapar:**

```bash
python main.py
```

| Adım | İşlem | Açıklama |
|------|-------|----------|
| 1 | **Parse** | `sarkilar.txt` → `data/lyrics.json` |
| 2 | **Temizle** | Genius metadata'sını ve etiketleri kaldırır |
| 3 | **Chunk'la** | Şarkıları 10 satırlık parçalara böler (2 satır overlap) |
| 4 | **Embedding** | Chunk'ları `multilingual-e5-base` ile vektöre çevirip MongoDB'ye kaydeder |
| 5 | **API Başlat** | FastAPI sunucusunu `http://localhost:8000`'de başlatır |

> ⚠️ İlk çalıştırmada embedding modeli indirilir (~1 GB). Sonraki çalıştırmalarda Adım 4 atlanır (MongoDB'de veri varsa).

Sunucu başladığında tarayıcı otomatik açılır:
- **Frontend:** `http://localhost:8000`
- **Swagger UI:** `http://localhost:8000/docs`

---

## 💬 Kullanım

### Web Arayüzü

1. `python main.py` çalıştır
2. Tarayıcıda `http://localhost:8000` adresine git
3. Mesajını yaz ve gönder
4. Sagopa Kajmer personasıyla sohbet et!

### API ile (cURL)

```bash
curl -X POST http://localhost:8000/api/v1/chat \
  -H "Content-Type: application/json" \
  -d '{"user_id": "test", "message": "Hayat nedir sence?"}'
```

### Örnek Yanıt

```json
{
  "status": "success",
  "persona": "Sagopa Kajmer",
  "reply": "Hayat dediğin bir nefes arası dostum...",
  "retrieved_context": ["İlgili şarkı sözü chunk'ları..."],
  "chunks_info": [
    {
      "title": "Sessiz Ve Yalnız",
      "text": "İlgili şarkı sözü parçası..."
    }
  ]
}
```

---

## 🧠 Mimari

```
Kullanıcı Mesajı
       │
       ▼
 ┌─────────────┐
 │  FastAPI     │  POST /api/v1/chat
 │  (api/)      │
 └──────┬──────┘
        │
        ▼
 ┌─────────────┐    ┌──────────────┐
 │  Retriever   │──▶│   MongoDB    │
 │  (rag/)      │    │  (vectors)   │
 └──────┬──────┘    └──────────────┘
        │  Top-3 benzer chunk (cosine similarity)
        ▼
 ┌─────────────┐
 │  Generator   │──▶ Ollama (llama3.1)
 │  (rag/)      │    System Prompt: Sagopa Kajmer Personası
 └──────┬──────┘
        │
        ▼
   AI Yanıtı
 (Sagopa üslubuyla)
```

**Akış:**
1. Kullanıcı mesajı `multilingual-e5-base` ile **embedding**'lenir
2. MongoDB'den tüm vektörlerle **cosine similarity** hesaplanır
3. **En benzer 3 chunk** seçilir
4. Chunk'lar + kullanıcı mesajı bir **prompt** olarak birleştirilir
5. **Ollama llama3.1** modeline Sagopa Kajmer persona system prompt'u ile gönderilir
6. Model, şarkı sözlerinden **ilham alarak** kendi cümleleriyle cevap verir

---

## 📝 Teknoloji Detayları

| Bileşen | Teknoloji |
|---------|-----------|
| **LLM** | Ollama — llama3.1 (8B, Q4_K_M, yerel) |
| **Embedding** | `intfloat/multilingual-e5-base` (Türkçe optimized) |
| **Veritabanı** | MongoDB (`sagopa_chatbot.vectors`) |
| **Backend** | FastAPI + Uvicorn |
| **Frontend** | Vanilla HTML/CSS/JS (dark tema) |
| **Chunking** | 10 satır/chunk, 2 satır overlap |
| **Veri Kaynağı** | Genius API — **468** Sagopa Kajmer şarkısı (Düetler dâhil) |

---

## 🛠️ Sorun Giderme

| Sorun | Çözüm |
|-------|-------|
| `ModuleNotFoundError` | `pip install -r requirements.txt` |
| `MongoDB connection refused` | MongoDB servisini başlat: `net start MongoDB` |
| `Ollama'ya bağlanılamadı` | Ollama'nın çalıştığından emin ol: `ollama serve` |
| `Model not found` | Modeli indir: `ollama pull llama3.1` |
| `CUDA not available` | `embedding_model.py`'de `device="cpu"` yap |
| Veritabanını sıfırla | MongoDB shell: `use sagopa_chatbot` → `db.vectors.drop()` |
| Yanıt çok yavaş | Ollama GPU hızlandırma ayarlarını kontrol et |
