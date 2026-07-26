# Olasılık & İstatistik — Yapay Zeka ile Bağlantısı Nereden Geliyor?

---

## Neden İstatistik?

Yapay zekaya bir şey öğretmek istediğimizde ona kural yazmıyoruz. Mesela elimizde binlerce hastane kaydı var ve bir yapay zekanın şeker hastalığını teşhis etmesini istiyoruz. Bunu şöyle yapabiliriz:

- Klasik yol: "Kan şekeri 126 mg/dL üzerindeyse hasta" gibi kurallar yaz.
- ML yolu: Binlerce örnek ver, kendi kuralını kendisi çıkarsın.

İşte burada istatistik devreye giriyor. Yapay zekanın "kendi kuralını çıkarmak" için kullandığı araçların tamamı istatistiksel yöntemlerdir.

---

## Temel İstatistik Kavramları

### Ortalama (Mean)
Veri setindeki değerlerin toplamının eleman sayısına bölümüdür. Modelin genel eğilimi anlamasına yardımcı olur.

**Örnek:**
```
Hasta kan şekeri değerleri: 98, 110, 145, 200, 87
Ortalama = (98 + 110 + 145 + 200 + 87) / 5 = 128
```

### Medyan (Median)
Veriler sıralandığında ortada kalan değerdir. Aykırı (anormal) değerlerden etkilenmez, bu yüzden bazı durumlarda ortalamadan daha güvenilirdir.

**Örnek:**
```
Maaşlar: 15.000, 18.000, 22.000, 25.000, 800.000
Ortalama = ~176.000   ← Yanıltıcı!
Medyan   = 22.000     ← Daha gerçekçi
```

### Varyans & Standart Sapma
Verilerin birbirinden ne kadar uzakta olduğunu ölçer. Düşük varyans → veriler birbirine yakın. Yüksek varyans → veriler dağınık.

Standart sapma ise varyansın karekökü olup aynı birimi kullanır, bu yüzden yorumlaması daha kolaydır.

---

## Veri Dağılımı (Data Distribution)

Hangi değerlerin ne sıklıkla görüldüğünü gösterir. Model eğitmeden önce bunu anlamak kritiktir.

**Örnek — Yaş dağılımı:**
```
18-25 yaş: ████████████  çok fazla
26-40 yaş: ██████        orta
41-60 yaş: ███           az
60+  yaş:  █             çok az
```

Eğer bu dağılımı incelemeden bir model eğitirsek, model genç yaşlara karşı önyargılı davranabilir.

---

## Normalizasyon ve Standardizasyon

Farklı ölçeklerdeki veriler modeli yanıltabilir:

```
Boy: 170 cm
Maaş: 45.000 TL
Yaş: 32
```

Bu değerlerin boyutları çok farklı. Model maaşı her zaman daha "önemli" görür, çünkü sayısal olarak çok büyük.

**Normalizasyon:** Tüm değerleri 0–1 arasına çeker.
```
Maaş 45.000 → ~0.45
Boy 170     → ~0.70
```

**Standardizasyon:** Ortalamayı 0, standart sapmayı 1 yapar. Neural Network, Logistic Regression ve SVM'de yaygın kullanılır.

---

## Olasılık — Modelın "Emin Değilim" Diyebilmesi

Bir model hiçbir zaman %100 emin değildir. Bir fotoğrafa bakıp "bu %87 ihtimalle kedi" der. Bu **olasılıksal** bir tahmindir.

**Örnek — E-posta spam tespiti:**

Model gelen bir e-postada "tebrikler!" kelimesini görünce şunu hesaplar:
```
P(spam | "tebrikler" kelimesi geçiyor) = 0.91
→ Bu mail büyük ihtimalle spam!
```

Bunu yapabilmesi için eğitim sırasında istatistik çıkarmış olması gerekir:
- Spam maillerde "tebrikler" kelimesi ne sıklıkla geçiyor?
- Normal maillerde ne sıklıkla?

Bu soruların cevabı istatistikten geliyor.

---

## Veri Dengesizliği (Imbalanced Dataset)

Gerçek hayattaki veriler çoğu zaman dengeli değildir.

**Örnek:**
```
100.000 işlem
   1.000 dolandırıcılık
  99.000 normal
```

Model eğer hiç düşünmeden herkese "normal" derse:
```
Accuracy = %99 → Ama hiçbir dolandırıcıyı yakalamadı!
```

Bu yüzden sadece **Accuracy** metriğine güvenmek yanıltıcıdır. Bunun yerine:

| Metrik | Ne Sorar? |
|--------|-----------|
| **Precision** | Dolandırıcı dediklerimin kaçı gerçekten dolandırıcı? |
| **Recall** | Gerçek dolandırıcıların kaçını yakaladım? |
| **F1 Score** | İkisinin dengeli ortalaması |

---

## Özet

İstatistik ve olasılık, yapay zekanın:

1. **Veriyi anlamasını** (dağılım, ortalama, aykırı değerler)
2. **Tahmin üretmesini** (olasılıksal çıktılar)
3. **Performansını ölçmesini** (accuracy, precision, recall)

sağlayan temeldir. Yapay zeka aslında çok gelişmiş bir istatistik motorudur — sadece bu motoru milyarlarca parametre ile çalıştırır.

> **Not:** Bir ML mühendisi veri setine bakınca şu soruları sorabilmelidir:
> - Veri dengeli mi?
> - Eksik değer var mı?
> - Aykırı değerler temizlendi mi?
> - Normalizasyon gerekiyor mu?
> - Veri seti modeli yanıltabilir mi?
