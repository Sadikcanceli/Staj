# Makine Öğrenmesi Türleri

---

## Makine Öğrenmesi Nedir?

Makine öğrenmesi (ML), bilgisayarların açıkça programlanmadan **veriden öğrenmesini** sağlayan algoritmalar bütünüdür.

Klasik programlamada kurallları sen yazarsın:
```
if fiyat > 1_000_000:
    "lüks konut"
else:
    "orta segment"
```

ML'de ise örnekleri verirsin, kural kendi çıkar:
```
Model: "Ah, bu özellikler bu sonuçla eşleşiyor...
        Yüksek fiyat, merkezi konum, büyük alan → lüks!"
```

---

## ML'nin Üç Ana Türü

### 1. Gözetimli Öğrenme (Supervised Learning)

Model, hem girdi (X) hem de bu girdinin doğru cevabı (Y) ile eğitilir.

**Benzetme:** Öğretmenin "Bu doğru, bu yanlış" diyerek öğrenciye geri bildirim vermesi.

```
[Örnek 1] E-posta: "Tebrikler, 100 TL kazandınız!" → Spam
[Örnek 2] E-posta: "Toplantı saati 14:00'e alındı"  → Normal
[Örnek 3] E-posta: "Faturanız hazır"                → Normal
[Örnek 4] E-posta: "Bedava iPhone kazan!"            → Spam

Model bu örneklerden öğrenir ve artık yeni e-postaları sınıflandırabilir.
```

**Alt Türleri:**

| Tür | Çıktı | Örnek |
|-----|-------|-------|
| Sınıflandırma | Kategori (spam/normal, hasta/sağlıklı) | E-posta filtresi, kanser tespiti |
| Regresyon | Sayı (fiyat, sıcaklık) | Ev fiyat tahmini, hava durumu |

**Yaygın Algoritmalar:**
- Linear Regression (regresyon)
- Logistic Regression (sınıflandırma)
- Karar Ağaçları (Decision Tree)
- Random Forest
- SVM (Support Vector Machine)
- Neural Network

**Gereksinim:** Etiketli veri — bu veriyi hazırlamak zahmetli ve pahalı olabilir.

---

### 2. Gözetimsiz Öğrenme (Unsupervised Learning)

Modele sadece girdi verilir, doğru cevap yoktur. Model veri içindeki yapıları, örüntüleri, grupları kendi keşfeder.

**Benzetme:** Yabancı bir ülkede hiç dil bilmeden yaşamak. Zaman içinde kalıpları fark edersin, ama kimse sana "bu doğru/yanlış" demez.

```
Müşteri verisi (yaş, alışveriş miktarı, sıklık):
Model 3 grup keşfeder:

Grup A: Genç, sık alışveriş, düşük tutar → "Öğrenci müşteri"
Grup B: Orta yaş, orta sıklık, yüksek tutar → "Aile müşterisi"
Grup C: Yaşlı, nadir alışveriş, yüksek tutar → "Premium müşteri"
```

Model bu grupları **kendi adlandırmaz**, sadece benzer olanları bir araya getirir. Gruplara anlam veren yine insandır.

**Yaygın Algoritmalar:**
- K-Means Clustering
- Hiyerarşik Kümeleme
- PCA (Boyut indirgeme)
- Autoencoder

**Kullanım Alanları:**
- Müşteri segmentasyonu
- Anomali tespiti (dolandırıcılık, sistem arızası)
- Öneri sistemleri
- Görüntü sıkıştırma

---

### 3. Pekiştirmeli Öğrenme (Reinforcement Learning)

Bir **ajan** (agent) bir ortamda kararlar alır. Her karar sonrası ödül veya ceza alır. Amaç: toplam ödülü maksimize etmek.

**Benzetme:** Bir çocuğun bisiklet öğrenmesi. Kimse ona adım adım anlatmaz. Düştükçe ne yapmamaması gerektiğini, başarılı olunca ne yapması gerektiğini öğrenir.

```
Ortam: Satranç tahtası
Ajan: Yapay zeka oyuncusu

Her hamle → Ödül veya Ceza
Oyun kazanma → +100 ödül
Oyun kaybetme → -100 ceza
İyi pozisyon → +5 ödül

Milyonlarca oyun sonrası → İnsan üstü satranç oynuyor (AlphaGo!)
```

**Kullanım Alanları:**
- Oyun oynayan yapay zekalar (AlphaGo, AlphaStar)
- Robotik kontrol
- Otonom araç navigasyonu
- ChatGPT'nin RLHF (Reinforcement Learning from Human Feedback) aşaması

---

## Karşılaştırmalı Özet

| Özellik | Gözetimli | Gözetimsiz | Pekiştirmeli |
|---------|-----------|-----------|-------------|
| Etiketli veri | Gerekli | Gerekmiyor | Gerekmiyor |
| Öğretmen var mı? | Evet | Hayır | Kısmen (ödül/ceza) |
| Amaç | Doğru tahmin | Yapı keşfi | Ödül maksimize |
| Örnek | Spam tespiti | Müşteri grupları | AlphaGo, RLHF |
| Zorluk | Etiket toplama | Yorumlama güç | Ortam tasarımı |

---

## Hangi Durumda Hangisi?

### Gözetimli Öğren:
- ✅ Doğru cevabı olan verilerin varsa
- ✅ Sınıflandırma veya tahmin yapacaksan
- ✅ Etiketleme için kaynağın varsa
- Örnekler: E-posta spam, hasta teşhisi, ev fiyat tahmini, görüntü sınıflama

### Gözetimsiz Öğren:
- ✅ Veri etiketlenmemişse ve etiketlemek zorsa
- ✅ Veri içindeki gizli yapıları keşfetmek istiyorsan
- ✅ Grupları insanın bile tanımlamadığı durumlar
- Örnekler: Müşteri segmentasyonu, anomali tespiti, öneri sistemi

### Pekiştirmeli Öğren:
- ✅ Bir ortamda karar alan sistem geliştiriyorsan
- ✅ Doğru cevap yok ama başarı/başarısızlık tanımlanabilirse
- ✅ Etkileşimli bir problem
- Örnekler: Oyun yapay zekaları, robotik, RLHF ile model hizalama

---

## ML Türleri ve Modern LLM İlişkisi

Modern büyük dil modelleri (GPT, Gemini, Claude) aslında **üç aşamalı eğitim** kullanır:

```
Aşama 1: Pre-training
→ Gözetimsiz öğrenme
→ Milyarlarca internet metninde "sonraki tokeni tahmin et"
→ Genel dil anlayışı kazanılır

Aşama 2: Supervised Fine-Tuning (SFT)
→ Gözetimli öğrenme
→ İnsan yazılı soru-cevap örnekleri
→ Talimat takip etmeyi öğrenir

Aşama 3: RLHF
→ Pekiştirmeli öğrenme
→ İnsan geri bildirimi ile ödül modeli
→ Zararlı veya yanlış cevapları azaltır
```

Yani ChatGPT sana iyi cevap veriyorsa, bunun arkasında üç farklı ML türü bir arada çalışıyor.
