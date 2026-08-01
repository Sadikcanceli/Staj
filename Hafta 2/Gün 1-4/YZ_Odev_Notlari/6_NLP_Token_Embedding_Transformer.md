# NLP, Token, Embedding ve Transformer Mimarisi

---

## NLP Nedir?

NLP (Natural Language Processing — Doğal Dil İşleme), bilgisayarların insan dilini anlama ve üretme yeteneğidir.

Hayatımızda her gün kullandığımız NLP uygulamaları:
- Google Translate (çeviri)
- Gmail'in spam filtresi
- Siri / Alexa gibi sesli asistanlar
- Otomatik tamamlama önerisi
- ChatGPT, Gemini, Claude

---

## Günümüz Yapay Zekaları ile Farkı ve Ortak Yanları

### NLP (Klasik Dönem — 2000'ler - 2017)

**Ortak Yanlar:**
- Metni anlama ve üretme hedefi
- İstatistiksel yaklaşımlar
- Kelime temsili (Word2Vec, GloVe)

**Farklar (Klasik NLP):**
- Kural tabanlı sistemler (regex, gramerler)
- N-gram modeller (istatistik üzerine)
- LSTM/RNN tabanlı modeller (sıralı işleme)
- Görev bazlı: sadece çeviri **ya da** sadece sınıflandırma

**Günümüz Yapay Zekaları (2017 sonrası):**
- Transformer mimarisi (paralel işleme)
- Tek model → onlarca farklı görev
- Milyarlarca parametre
- Bağlamı çok daha iyi anlama
- Akıl yürütme, kod yazma, çizim yorumlama

---

## Token Nedir?

Modeller metni doğrudan kelime kelime değil, **token** adı verilen parçalara bölerek işler.

**Token ≠ Kelime**

```
"Merhaba dünya!"

Tokenlar:
["Merha", "ba", " dünya", "!"]
```

Ya da daha modern tokenizer ile:
```
"transformer"
→ ["transform", "er"]

"yapay zeka"
→ ["yap", "ay", " ze", "ka"]
```

**Neden kelime değil de token?**
1. Sözlük boyutunu küçük tutar
2. Bilinmeyen kelimeleri parçalara bölerek idare edebilir
3. Farklı dillerde tutarlı çalışır

**GPT-4'te yaklaşık 100.000 token var.** Bir token ortalama ~4 karakter veya ~3/4 kelime.

```python
# Örnek — Basit tokenizer mantığı
cumle = "Bu bir deneme cümlesidir."
tokenlar = cumle.split()  # Basit yaklaşım
# ['Bu', 'bir', 'deneme', 'cümlesidir.']

# Gerçek tokenizer (tiktoken, sentencepiece vs.) çok daha karmaşık
```

---

## Embedding Nedir?

Tokenlara anlam kazandıran sayısal temsillerdir. Her token bir vektöre (sayı dizisine) dönüştürülür.

**Neden gerekli?**

Bilgisayar "kedi" kelimesini işleyemez. Ama `[0.3, -0.7, 1.2, 0.5, ...]` gibi bir vektörü işleyebilir.

**Embedding'in sihri:**

Anlamca benzer kelimeler, vektör uzayında birbirine yakın olur.

```
"kral"  → [0.9, 0.1, 0.8, ...]
"kraliçe" → [0.9, 0.1, 0.2, ...]
"araba"   → [-0.2, 0.7, -0.4, ...]
```

Ünlü embedding işlemi:
```
kral - adam + kadın ≈ kraliçe
```

Bu matematiksel bir işlem! Model "kral" ile "kraliçe" arasındaki farkı öğreniyor.

**Embedding boyutu:** GPT-3'te 12.288, LLaMA 3 70B'de 8.192. Boyut arttıkça daha zengin anlam temsili.

---

## Transformer Mimarisi

2017'de Google araştırmacıları "Attention is All You Need" makalesiyle tanıttı.

**Neden önemliydi?**

Önceki modeller (RNN, LSTM) veriyi **sırayla** işliyordu:
```
"Ali kitabı masaya bıraktı"
 Ali → kitabı → masaya → bıraktı (sıralı)
```

Bu iki büyük sorun yaratıyordu:
1. **Paralel işleme mümkün değil** → Eğitim yavaş
2. **Uzun cümlelerde bilgi kaybı** → "vanishing gradient"

Transformer her şeyi **aynı anda** işler ve her kelime diğer tüm kelimelere "bakabilir".

---

## Positional Encoding

Transformer paralel işlediği için kelime sırasını bilmez. Bunu düzeltmek için her token'a konumunu belirten bir vektör eklenir.

```
"Ben seni seviyorum" ≠ "Seni ben seviyorum"
```

Anlam benzer ama aynı değil. Positional Encoding bu farkı modele öğretir.

```
Token Embedding + Pozisyon Vektörü = Modele Giren Vektör
```

---

## Attention (Dikkat Mekanizması)

Transformer'ın kalbidir. Her token, diğer tüm tokenlarla ilişkisini hesaplar.

**Örnek:**
```
"Asistan dosyayı buldu çünkü o düzenliydi"
                                    ↑
                              "o" kimi kastediyor?
```

Attention mekanizması "o" kelimesinden "dosya"ya güçlü bir bağ kurar:
```
"o" → "asistan": 0.08
"o" → "dosyayı": 0.73  ← güçlü ilişki!
"o" → "buldu":   0.12
```

### Query, Key, Value (Q, K, V)

Her token üç farklı vektöre dönüştürülür:

| Vektör | Anlamı | Benzetme |
|--------|--------|----------|
| **Query (Q)** | "Ben ne arıyorum?" | Kütüphane araması |
| **Key (K)** | "Ben neyim/ne içeriyorum?" | Kitap etiketi |
| **Value (V)** | "Seçilirse ne bilgi veririm?" | Kitabın içeriği |

```
Attention Skoru = softmax(Q × K^T / √d) × V
```

Her kelime, Query'siyle diğer kelimelerin Key'leriyle bir "uyum skoru" hesaplar. En yüksek skorlu kelimelerden gelen Value'lar öne çıkar.

---

## Multi-Head Attention

Tek bir attention kafası yerine, birden fazla paralel attention kafası kullanılır.

**Neden?**

Bir cümle birçok farklı ilişki içerebilir:
- Kafa 1: Özne-nesne ilişkisi
- Kafa 2: Zaman ilişkisi
- Kafa 3: Yer-konum ilişkisi

```
"Mehmet dün İstanbul'dan İzmir'e gitti."

Kafa 1 (özne-eylem): Mehmet → gitti
Kafa 2 (zaman):      dün → gitti
Kafa 3 (konum):      İstanbul'dan → İzmir'e
```

Sonuçlar birleştirilir → tek bir zengin temsil ortaya çıkar.

---

## Transformer Block

Her transformer bloğu şunları içerir:

```
Girdi
  ↓
[Multi-Head Self-Attention]
  ↓
[Residual Connection + Layer Norm]
  ↓
[Feed Forward Network]
  ↓
[Residual Connection + Layer Norm]
  ↓
Çıktı (bir sonraki bloğun girdisi)
```

### Layer Norm
Her katmandan sonra değerleri normalize eder. Eğitimi stabil tutar, büyük değerlerin modeli bozmasını engeller.

### Feed Forward Network
Her pozisyon için bağımsız bir tam bağlantılı ağ. Attention'ın öğrendiği ilişkileri daha derin işler.

### Residual Connection
Girdiyi doğrudan çıktıya ekler:
```
Çıktı = İşlem(Girdi) + Girdi
```
Bu sayede çok derin ağlarda gradient kaybolmaz.

---

## Token Prediction (Sonraki Token Tahmini)

LLM'ler temel olarak şunu yapar: **"Bir sonraki token ne olmalı?"**

```
"Yapay zeka çok" → ???

Model hesaplar:
"hızlı"    → %23
"güçlü"    → %41
"pahalı"   → %18
"karmaşık" → %11
...

En yüksek ihtimalli: "güçlü"
Çıktı: "Yapay zeka çok güçlü"
```

Bu işlem token token tekrar eder. Cümle bittikçe bağlam büyür, her yeni tahmin önceki tüm tokenlara bakarak yapılır.

---

## Özet — Akış

```
Kullanıcı Girdi
      ↓
  Tokenizer (metin → token ID'leri)
      ↓
  Embedding (token ID → vektör)
      ↓
  Positional Encoding (konum bilgisi eklenir)
      ↓
  [N adet Transformer Block]
      Multi-Head Attention → her token diğerleriyle konuşur
      Feed Forward Network → daha derin işleme
      Layer Norm + Residual
      ↓
  Son Katman → Tüm vocab üzerinde olasılık dağılımı
      ↓
  En yüksek olasılıklı token seçilir
      ↓
  Tekrar et (cümle bitene kadar)
```
