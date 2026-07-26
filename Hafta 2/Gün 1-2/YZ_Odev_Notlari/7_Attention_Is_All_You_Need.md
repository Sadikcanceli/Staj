# "Attention Is All You Need" — Neden Devrim Niteliğinde?

---

## Makale Hakkında

**Başlık:** Attention Is All You Need  
**Yıl:** 2017  
**Yazarlar:** Ashish Vaswani ve ekibi (Google Brain & Google Research)  
**Yayın:** NeurIPS 2017  

Bu makale yapay zeka tarihinin en çok atıf alan çalışmalarından biridir. 2017'de yayınlandığında alandaki herkesi şaşırttı. Bugün bildiğimiz tüm büyük dil modellerinin (GPT, BERT, LLaMA, Gemini, Claude...) temelinde bu makale yatıyor.

---

## O Güne Kadar Ne Vardı?

2017'den önce NLP'de hâkim olan iki mimari vardı:

### RNN (Recurrent Neural Network)
Metni kelime kelime, soldan sağa işler. Bir önceki adımın çıktısını bir sonrakine taşır.

```
"Ben" → "seni" → "çok" → "seviyorum"
  h1  →   h2  →   h3  →    h4
```

**Problemi:**
- **Paralel işleme yok** → Her kelime önceki bitmeden başlayamaz. Büyük veri setleri için yavaş.
- **Uzun bağımlılıkları unutur** → "Ben dün İstanbul'dan yola çıkıp, araba ile 6 saat süren bir yolculuğun ardından sonunda..." diye giden bir cümlede "Ben"i ne zaman unutur?

### LSTM (Long Short-Term Memory)
RNN'in hafıza sorununu kısmen çözdü. Önemli bilgileri "saklamak" için özel kapılar eklendi.

**Problemi:**
- RNN'den daha iyi ama hâlâ sıralı işleme zorunluluğu var
- Çok uzun bağlamlarda hâlâ zorlanıyor
- Paralel işleme hâlâ mümkün değil

---

## Makale Ne Önerdi?

"RNN ve LSTM'e hiç gerek yok. **Dikkat (Attention) mekanizması tek başına yeterli.**"

Ve başlığını da buna uygun koydu: **"Attention Is All You Need"**

Bu o dönem için oldukça cesur bir iddiaydi. Alandaki birçok araştırmacı şüpheyle yaklaştı.

**Transformer'ın getirdiği yenilikler:**

1. **Paralel işleme:** Tüm kelimeler aynı anda işlenir. GPU'lar buna bayılır.
2. **Self-Attention:** Her kelime diğer tüm kelimelere eş zamanlı bakabilir.
3. **Ölçeklenebilirlik:** Daha fazla veri, daha fazla parametre → Sürekli daha iyi sonuç.

---

## Neden Devrim?

### Ölçek Problemi Çözüldü

RNN/LSTM'in en büyük handikabı sıralı işlemeydi. Paralel yapamıyordu. Bu yüzden büyük veri setlerinde eğitmek imkânsız derecede yavaştı.

Transformer ile:
```
1 milyon cümle   → Paralel işle → Hızlı!
1 milyar cümle   → Paralel işle → Hâlâ hızlı!
1 trilyon token  → Paralel işle → GPT-4 doğdu!
```

### Bağlam Anlama Patladı

```
"Bankaya gittim ve hesabımı açtım."  → banka = finans kurumu
"Dereye gidip bankada oturduk."      → banka = nehir kenarı
```

Self-Attention, aynı kelimenin farklı bağlamlarda farklı anlam taşıdığını öğrenebildi.

### Transfer Learning Kapısını Açtı

BERT (2018), GPT-2 (2019), T5 (2019) — hepsi Transformer temelli. Bu modeller büyük veri üzerinde eğitildikten sonra küçük veri setleriyle ince ayar (fine-tuning) yapılabildi.

Artık "az verim var, model eğitemem" sorunu ortadan kalktı. Büyük model eğit → küçük veri ile görevini öğret.

---

## Makalenin Hayatımıza Etkileri

```
2017: "Attention Is All You Need" makalesi
       ↓
2018: BERT (Google) — Dil anlama konusunda devrim
       ↓
2019: GPT-2 (OpenAI) — Metin üretimi
       ↓
2020: GPT-3 — 175 milyar parametre, "yapay genel zeka mı?" tartışmaları
       ↓
2022: ChatGPT — Halka açık yapay zeka çağı başladı
       ↓
2023: GPT-4, LLaMA, Gemini...
       ↓
2024-2026: Agent AI, Multimodal modeller, trilyonlarca parametre
```

Bunların hepsinin temelinde tek bir makale var.

---

## Makale Neden Önemliydi — Özet

| Öncesi | Sonrası |
|--------|---------|
| Sıralı işleme | Paralel işleme |
| Uzun bağlamlarda hafıza kaybı | Tüm bağlama erişim |
| Yavaş eğitim | Hızlı eğitim |
| Görev bazlı modeller | Genel amaçlı modeller |
| Milyonlarca parametre | Trilyonlarca parametre |

> **Makaleye derinlemesine girmek zorunda değilsin.** Ana mesajı anlamak yeterli:  
> **"Sıralı işlemeye ihtiyacın yok. Attention her şeyi halledebilir."**  
> Bu fikir, modern yapay zekanın doğmasını sağladı.
