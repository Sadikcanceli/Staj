# Native RAG Projesi - Kullanım Kılavuzu

## Proje Hakkında

Bu proje, **hazır RAG kütüphaneleri kullanmadan** (LangChain, LlamaIndex vb. **YOK**) sıfırdan yazılmış bir **Native RAG (Retrieval-Augmented Generation)** uygulamasıdır.

Proje, bir metin belgesini (`metin.txt`) yükler, parçalar, vektörleştirir ve kullanıcının sorularını bu belgeden cevaplar. Belgede olmayan sorulara ise **"Bilgi bulunamadı"** yanıtı verir (halüsinasyon engelleme).

---

## Gereksinimler

| Gereksinim | Açıklama |
|---|---|
| **Python 3.10+** | Python 3.10 veya üzeri kurulu olmalıdır |
| **numpy** | Kosinüs benzerliği hesaplamak için |
| **requests** | Google Gemini API ile iletişim için |
| **Google Gemini API Key** | `config.py` içinde tanımlı |

### Kurulum

```bash
pip install numpy requests
```

---

## Dosya Yapısı

```
Uygulama/
├── config.py          # Yapılandırma (API key, model adları, parametreler)
├── chunker.py         # Metin yükleme ve parçalama (Chunking)
├── embedder.py        # Vektörleştirme (Google Gemini Embedding API)
├── retriever.py       # Kosinüs benzerliği araması (numpy)
├── generator.py       # Prompt oluşturma ve cevap üretme (Gemini API)
├── rag_pipeline.py    # Tüm bileşenleri birleştiren NativeRAG sınıfı
├── main.py            # İnteraktif soru-cevap modu (ana program)
├── test_rag.py        # Otomatik test senaryoları
├── metin.txt          # Kaynak belge (Kutsal Roma İmparatorluğu)
└── README.md          # Bu dosya
```

---

## Nasıl Çalıştırılır?

### 1. İnteraktif Mod (Serbest Soru Sorma)

Terminalde proje klasörüne gidip şu komutu çalıştırın:

```bash
cd "c:\Users\Sadık\Desktop\Staj\Hafta 3\Gün 1-5\Uygulama"
python main.py
```

Program şu adımları otomatik olarak yapar:
1. `metin.txt` dosyasını yükler
2. Metni 500 karakterlik parçalara ayırır (100 karakter örtüşme ile)
3. Her parçayı Gemini Embedding API ile vektörleştirir
4. **İnteraktif mod** başlar - istediğiniz soruyu sorun!

**Örnek kullanım:**
```
>> Sorunuz: Kutsal Roma İmparatorluğu ne zaman kurulmuştur?
>> Sorunuz: Şarlman kimdir?
>> Sorunuz: cikis    (programdan çıkmak için)
```

### 2. Otomatik Test Modu

Önceden tanımlı test sorularıyla sistemi otomatik olarak test etmek için:

```bash
python test_rag.py
```

Bu mod:
- **5 belge içi soru** sorar → doğru cevap bekler
- **3 belge dışı soru** sorar → "Bilgi bulunamadı" bekler (halüsinasyon testi)
- Sonuçları bir rapor olarak gösterir

---

## RAG Hattı Nasıl Çalışır?

```
┌─────────────────────────────────────────────────────────────┐
│                    INDEKSLEME AŞAMASI                       │
│                                                             │
│  metin.txt ──► Chunking ──► Embedding ──► Vektör Deposu    │
│               (chunker.py)  (embedder.py)                   │
└─────────────────────────────────────────────────────────────┘
                           │
                           ▼
┌─────────────────────────────────────────────────────────────┐
│                     SORGULAMA AŞAMASI                       │
│                                                             │
│  Kullanıcı ──► Soru      ──► Embedding  ──► Cosine Sim.    │
│  Sorusu       Vektörü       (embedder.py)  (retriever.py)  │
│                                                  │          │
│                                     En Benzer 3 Parça      │
│                                                  │          │
│                                                  ▼          │
│                              Prompt + LLM ──► CEVAP        │
│                              (generator.py)                 │
└─────────────────────────────────────────────────────────────┘
```

### Adım Adım:

1. **Parçalama (Chunking)** - `chunker.py`
   - `metin.txt` okunur
   - 500 karakter boyutunda, 100 karakter örtüşmeli parçalara ayrılır
   - Örtüşme sayesinde cümle ortasından bölünen bağlamlar kaybolmaz

2. **Vektörleştirme (Embedding)** - `embedder.py`
   - Her parça Google Gemini `gemini-embedding-001` API'sine gönderilir
   - 3072 boyutlu sayısal vektörler döner
   - Bu vektörler metnin "anlamsal parmak izi" gibidir

3. **Benzerlik Araması (Retrieval)** - `retriever.py`
   - Kullanıcının sorusu da vektöre dönüştürülür
   - Tüm parça vektörleriyle **Kosinüs Benzerliği** hesaplanır:
     ```
     cos(θ) = (A · B) / (||A|| × ||B||)
     ```
   - En yüksek skorlu 3 parça seçilir

4. **Üretim (Generation)** - `generator.py`
   - Seçilen parçalar + soru birleştirilerek bir **prompt** oluşturulur
   - Prompt'ta modele "sadece verilen bağlamla cevap ver" kuralı verilir
   - Gemini `gemini-flash-lite-latest` modeli ile cevap üretilir

---

## Yapılandırma (config.py)

`config.py` dosyasındaki parametreleri değiştirebilirsiniz:

| Parametre | Varsayılan | Açıklama |
|---|---|---|
| `GEMINI_API_KEY` | `AQ.Ab8R...` | Google Gemini API anahtarınız |
| `EMBEDDING_MODEL` | `gemini-embedding-001` | Vektörleştirme modeli |
| `GENERATION_MODEL` | `gemini-flash-lite-latest` | Cevap üretme modeli |
| `CHUNK_SIZE` | `500` | Parça boyutu (karakter) |
| `CHUNK_OVERLAP` | `100` | Parçalar arası örtüşme (karakter) |
| `TOP_K` | `3` | Getirilecek en benzer parça sayısı |

---

## Kendi Belgenizi Kullanma

Farklı bir belge ile RAG çalıştırmak için:

1. Belgenizi `.txt` formatında proje klasörüne koyun
2. `main.py` veya `test_rag.py` içindeki `DOCUMENT_PATH` değişkenini güncelleyin:
   ```python
   DOCUMENT_PATH = os.path.join(
       os.path.dirname(os.path.abspath(__file__)), "benim_belgem.txt"
   )
   ```
3. Test sorularını kendi belgenize göre güncelleyin (`test_rag.py` içinde)

---

## Sık Karşılaşılan Sorunlar

### Rate Limit Hatası (429)
API ücretsiz katmanında dakikada sınırlı istek yapılabilir. Program otomatik olarak bekleyip tekrar dener. Çok fazla alıyorsanız:
- `embedder.py` içindeki `time.sleep(1.5)` değerini artırın
- `test_rag.py` içindeki `time.sleep(5)` değerini artırın

### Türkçe Karakter Sorunu
Tüm print mesajları ASCII-uyumlu Türkçe ile yazılmıştır. Ek olarak:
- `main.py` ve `test_rag.py` dosyalarında `sys.stdout.reconfigure(encoding="utf-8")` kullanılır
- Terminalde çalıştırırken `$env:PYTHONIOENCODING='utf-8'` ayarlayabilirsiniz

### API Key Hatası
`config.py` içindeki `GEMINI_API_KEY` değerini kontrol edin. Yeni key almak için: https://aistudio.google.com/apikey

---

## Kullanılan Teknolojiler

| Bileşen | Teknoloji | Kullanım Amacı |
|---|---|---|
| Parçalama | **Saf Python** | Metin bölme (hazır kütüphane yok) |
| Vektörleştirme | **Google Gemini API** | `gemini-embedding-001` modeli |
| Benzerlik | **numpy** | Kosinüs benzerliği hesaplama |
| Üretim | **Google Gemini API** | `gemini-flash-lite-latest` modeli |
| HTTP | **requests** | API çağrıları |

> **NOT:** LangChain, LlamaIndex veya başka bir hazır RAG framework'ü **kesinlikle kullanılmamıştır**. Tüm RAG hattı sıfırdan yazılmıştır.
