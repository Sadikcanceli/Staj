# LLM Mimarileri Analizi — 2025-2026 Benchmark ve Karşılaştırma

---

## LLM Nedir?

**LLM (Large Language Model — Büyük Dil Modeli)**, milyarlarca hatta trilyonlarca parametreye sahip, Transformer mimarisi üzerine inşa edilmiş derin öğrenme sistemleridir.

Temel görevi basit: **"Bir sonraki token ne olmalı?"**

Ama bu basit görevi milyarlarca parametreyle ve sonsuz miktarda veriyle yapınca ortaya çıkan sistem gerçekten şaşırtıcı yetenekler kazanıyor.

**Modern LLM'lerin üç eğitim aşaması:**

```
Pre-Training    → İnternetteki tüm metinden dil öğren (gözetimsiz)
Fine-Tuning     → İnsan talimatlarını takip etmeyi öğren (gözetimli)
RLHF/Alignment → İnsan değerlerine uygun davranmayı öğren (pekiştirmeli)
```

---

## Tüm Modeller Transformer Temelli

2025-2026 yılında piyasadaki tüm büyük modeller aynı temel üzerine inşa edilmiştir:

```
Metin
  ↓ Tokenization
  ↓ Embedding
  ↓ Positional Encoding
  ↓ [N adet Transformer Block]
    ↓ Multi-Head Attention
    ↓ Feed Forward Network
    ↓ Layer Norm + Residual
  ↓ Output Layer (token olasılıkları)
```

Peki modeller birbirinden neden bu kadar farklı? **Transformer'ın üzerine eklenen mimari yenilikler** nedeniyle.

---

## İncelenen Modeller

| Şirket | Model | Öne Çıkan Özellik |
|--------|-------|-------------------|
| OpenAI | GPT-4o / o3 | Multimodal, reasoning |
| Anthropic | Claude 3.5 Sonnet | Kod yazma, uzun bağlam |
| Google | Gemini 2.0 Flash/Pro | Multimodal, hız |
| Meta | LLaMA 3.1 405B | Açık kaynak, MoE |
| DeepSeek | DeepSeek-V3 / R1 | MoE, verimlilik |
| Alibaba | Qwen 2.5 Max | Çok dilli, MoE |
| xAI | Grok 2 | Gerçek zamanlı bilgi |
| Mistral | Mistral Large 2 | Verimli, açık ağırlıklar |

---

## Mimari Karşılaştırma

### Sparse Mixture of Experts (MoE)

Klasik modelde tüm parametreler her token için aktif olur. MoE'de ise sadece "uzman" alt ağlar seçilir.

```
Klasik: 70 milyar parametre → Hepsi her seferinde çalışır
MoE:    140 milyar parametre (toplam) ama her token için sadece
        ~20 milyar aktif → "Çağrılan uzman" modeli
```

**Avantajı:** Toplam parametre sayısı yüksek → daha fazla bilgi. Ama aktif parametre az → daha hızlı ve ucuz.

**MoE kullananlar:** Llama 4, DeepSeek-V3/V4, Qwen, Grok

---

### Context Window (Bağlam Penceresi)

Modelin aynı anda "görebileceği" maksimum token sayısı.

| Model | Context Window |
|-------|---------------|
| GPT-4o | 128K token |
| Claude 3.5 Sonnet | 200K token |
| Gemini 1.5 Pro | 1M token |
| Llama 3.1 405B | 128K token |
| Llama 4 Scout | 10M token (iRoPE ile) |

**Neden önemli?** Uzun dokümanlar, uzun konuşmalar, büyük kod tabanları için kritik.

**iRoPE (Llama 4):** Özel pozisyonel kodlama yöntemi. 10 milyon token context'i mümkün kılar. "Lost in the Middle" problemini azaltır.

---

### Multi-Token Prediction (MTP) — Qwen

Klasik modeller bir seferde tek token üretir:
```
"Merhaba" → "nasıl" (bir adım)
"Merhaba nasıl" → "sın" (bir adım)
```

MTP aynı anda birden fazla token tahmin eder:
```
"Merhaba" → "nasılsın" (tek adımda 2 token!)
```

**Avantajı:** Çıkarım hızı önemli ölçüde artar.

---

### Compressed Attention (DeepSeek)

Multi-Head Attention'da Key ve Value matrisleri çok bellek harcar. DeepSeek bunları sıkıştırır.

```
Klasik Attention: 16 kafa × (K + V) = büyük bellek
DeepSeek MLA:     Sıkıştırılmış K ve V → %90 daha az KV cache
```

**Avantajları:**
- Çok daha az GPU belleği
- Daha uzun context mümkün
- API maliyetleri düşer

---

### Dynamic Reasoning (Akıllı Hesaplama Ayırma)

Eski modeller her soruya aynı miktarda "düşünme" harcardı. Yeni modeller sorunun zorluğuna göre ayarlar:

```
"2 + 2 = ?" → Hızlı yanıt (minimal hesaplama)
"Bu kod neden 3. thread'de race condition'a giriyor?" 
             → Derin düşünme modu (uzun reasoning chain)
```

| Model | Özellik Adı |
|-------|------------|
| GPT o3 | Max Reasoning Effort |
| Gemini | Dynamic Thinking |
| Grok | Reasoning Effort |
| Mistral | Dynamic Reasoning |

---

### Early Fusion (Llama 4)

Çoğu multimodal modelde görsel ve metin ayrı işlenir, sonra birleştirilir:
```
Resim → Görsel encoder → Metin encoder → Birleştir → Model
```

Early Fusion'da başlangıçtan itibaren birlikte işlenir:
```
Resim + Metin → Tek encoder → Transformer
```

**Avantajı:** Model görsel ve dili daha derin şekilde ilişkilendirebiliyor.

---

## Benchmark Karşılaştırması

### Kod Yazma — SWE-Bench

Gerçek GitHub hataları üzerinde test:

| Model | Skor |
|-------|------|
| Claude 3.5 Sonnet | %49.0 |
| GPT-4o | %38.0 |
| DeepSeek-V3 | %42.0 |
| Gemini 2.0 Flash | ~%35 |

**Değerlendirme:** Claude, kod tabanı anlama ve çok dosyalı düzenlemelerde öne çıkıyor.

### Akıl Yürütme — MMLU Pro

Çok alanı kapsayan zorlu sorular:

| Model | Skor |
|-------|------|
| GPT-4o | %72.6 |
| Claude 3.5 Sonnet | %73.4 |
| Gemini 2.0 Pro | ~%74 |
| DeepSeek-V3 | ~%71 |

### Hız ve Maliyet

| Model | Hız (token/sn) | Maliyet (relatif) |
|-------|---------------|------------------|
| Gemini 2.0 Flash | +++++ | $ (ucuz) |
| GPT-4o mini | ++++ | $$ |
| Claude 3.5 Haiku | ++++ | $$ |
| DeepSeek-V3 | ++++ | $ (çok ucuz) |
| GPT-4o | ++ | $$$$ |
| Claude 3.5 Sonnet | ++ | $$$$ |

---

## Güçlü/Zayıf Yönler

| Model | Güçlü | Zayıf |
|-------|-------|-------|
| GPT-4o | Genel kullanım, araç çağrısı | Fiyat |
| Claude 3.5 Sonnet | Kod, uzun bağlam, analiz | Fiyat |
| Gemini 2.0 Flash | Hız, çok modlu, maliyet | Derinlikli akıl yürütme |
| DeepSeek-V3 | Maliyet, verimlilik, kod | Ekosistem boyutu |
| Llama 3.1 405B | Açık kaynak, özelleştirme | Altyapı gereksinimi |
| Mistral | Verimlilik, açık ağırlıklar | Sınırlı ekosistem |

---

## Dikkat Çeken Teknolojiler

### Context Caching
Gemini ve DeepSeek tarafından yoğun kullanılır:
- Aynı sistem prompt'u defalarca gönderiyorsan, ilk seferden sonra önbelleğe alınır
- API maliyetini önemli ölçüde düşürür
- Uzun bağlam kullanımını ekonomik kılar

### Subagent Sistemleri (GPT o3)
Model sadece cevap üretmekle kalmaz, alt görevler yaratır ve bunları bağımsız olarak yönetir:
```
Ana görev: "Bu projeyi analiz et"
  → Subagent 1: Kod analizi yap
  → Subagent 2: Dokümantasyonu oku
  → Subagent 3: Bağımlılıkları kontrol et
  → Sonuçları birleştir
```

---

## Mantıklı Bulunan Ama Az Kullanılan Teknikler

Raporlar incelendiğinde bazı teknikler dikkat çekici ama çok az modelde kullanılıyor:

**Multi-Token Prediction (MTP):** Qwen dışında yaygın değil. Çıkarım hızını artırması çok değerli, daha fazla modelde kullanılabilir.

**Compressed Attention (MLA):** DeepSeek'e özgü. Bellek verimliliği müthiş ama diğer şirketler benimsemedi. Açık kaynak olan DeepSeek sayesinde inceleyen var ama uyarlayan yok.

**iRoPE:** Sadece Llama 4 Scout'ta. 10M token context çılgın bir yetenek. Neden diğerleri bunu denemedi?

**Early Fusion:** Multimodal modeller için çok daha doğal bir yaklaşım gibi görünüyor. Ama çoğu model hâlâ ayrı encoder yaklaşımını kullanıyor.

---

## Sonuç

2025-2026 itibarıyla "en iyi model" diye bir şey yok. Her model belirli alanlarda öne çıkıyor:

```
Kod yazma:             Claude 3.5 Sonnet
Hız + Maliyet:         Gemini Flash / DeepSeek
Uzun bağlam:           Gemini 1.5 Pro
Açık kaynak:           LLaMA, Mistral, DeepSeek
Genel kullanım:        GPT-4o, Claude
```

Tüm bu modeller aynı Transformer temelini paylaşıyor. Farkları:
- Ne kadar büyük eğitildikleri
- Hangi mimari yenilikleri ekledikleri
- Hangi alanlara odaklandıkları
