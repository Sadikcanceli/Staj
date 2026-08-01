# ML Temelleri — Model, Parametre, Eğitim, Loss ve Veri Bölme

---

## Model Nedir?

Model, veriden örüntü öğrenen matematiksel bir yapıdır. Ama bunu çok soyut düşünme. Aslında model, "girdi verildiğinde ne çıkar?" sorusuna cevap veren bir fonksiyondur.

**Gerçek hayat benzetmesi:**

Bir emlakçı yıllarca ev sattıkça farkında olmadan bir "model" oluşturur:
- 3+1, bahçeli, merkezi konum → yüksek fiyat
- 1+0, bodrum kat → düşük fiyat

ML modeli de tam olarak bunu yapar ama matematiksel olarak ve çok daha fazla örnek üzerinden.

**Örnek modeller:**
```
Linear Regression   → Fiyat tahmini
Logistic Regression → Spam/Normal ayrımı
Random Forest       → Hastalık teşhisi
Neural Network      → Görüntü tanıma, dil modelleme
```

---

## Parametre Nedir?

Parametreler, modelin eğitim sırasında **kendisi tarafından öğrenilen** sayısal değerlerdir.

**Benzetme:**

Bir terazi düşün. Kefelerindeki ağırlıklar parametredir. Model eğitim boyunca bu ağırlıkları ayarlar.

```
Ev fiyatı = w1 × metrekare + w2 × oda_sayısı + w3 × merkeze_uzaklık + bias
```

Burada `w1`, `w2`, `w3` parametrelerdir. Eğitimden önce rastgele sayılardır, eğitim bittikten sonra doğru değerleri almış olurlar.

**GPT-4'te ~1.8 trilyon parametre var.**

### Hyperparameter Nedir?

Parametreden farklı olarak, **geliştirici tarafından belirlenen** ayarlardır. Model bunları öğrenmez.

```python
learning_rate = 0.001    # Öğrenme hızı
batch_size    = 32       # Kaç örnekle çalışalım?
epochs        = 50       # Veriyi kaç kez görelim?
optimizer     = "AdamW"  # Hangi güncelleme algoritması?
```

---

## Eğitim (Training) Nedir?

Eğitim, modelin parametrelerini sürekli güncelleyerek daha iyi tahminler yapmayı öğrenmesidir.

Eğitim döngüsü şöyle işler:

```
1. Veri al
      ↓
2. Tahmin yap (Forward Pass)
      ↓
3. Hatayı hesapla (Loss)
      ↓
4. Hatanın nereden geldiğini bul (Backpropagation)
      ↓
5. Parametreleri güncelle (Optimizer)
      ↓
6. Başa dön
```

Bu döngü binlerce, milyonlarca kez tekrar eder. Her tekrarda model biraz daha iyi hale gelir.

---

## Loss Nedir?

Loss (Kayıp), modelin ne kadar hata yaptığını gösteren tek bir sayıdır.

```
Gerçek değer: Kedi
Modelin tahmini: Köpek
→ Loss = Büyük (ceza var)

Gerçek değer: Kedi
Modelin tahmini: Kedi
→ Loss = Küçük (az ceza)
```

**Temel Loss fonksiyonları:**

| Fonksiyon | Kullanım alanı |
|-----------|----------------|
| MSE (Mean Squared Error) | Regresyon (sayı tahmini) |
| MAE (Mean Absolute Error) | Regresyon (daha sağlam) |
| Cross Entropy Loss | Sınıflandırma |
| Binary Cross Entropy | İkili sınıflandırma |

**Amaç:** Loss'u mümkün olduğunca **azaltmaktır**. Loss azaldıkça model iyileşiyor demektir.

---

## Train / Validation / Test

Elimizdeki veriyi üçe böleriz:

```
Toplam Veri: 100.000 örnek
├── Train (Eğitim): %70 → 70.000
├── Validation (Doğrulama): %15 → 15.000
└── Test (Sınav): %15 → 15.000
```

**Her birinin rolü:**

### Train
Model burada öğrenir. Parametreler bu veri üzerinde güncellenir.

### Validation
Eğitim sırasında modeli denetlemek için kullanılır. Model bu veriyi görmez ama biz bu veriden gelen sonuçları izleriz.

```
Epoch 10 → Validation Accuracy: %80
Epoch 20 → Validation Accuracy: %88
Epoch 30 → Validation Accuracy: %91
Epoch 40 → Validation Accuracy: %89  ← düştü! Overfitting başladı
```

### Test
Model tamamen bittikten sonra **yalnızca bir kez** kullanılır. Gerçek performansı ölçer.

> ⚠️ Test seti asla eğitim sürecinde kullanılmamalıdır. Bir kez kullanılır ve o da en son.

---

## Batch ve Epoch

### Epoch
Modelin tüm eğitim verisini bir kez görmesi.

```
70.000 veri → 1 Epoch = 70.000 örneği gördü
Epoch sayısı = 50 → Aynı veriyi 50 kez gördü
```

### Batch
Modelin aynı anda gördüğü veri parçası.

```
70.000 veri, Batch Size = 100
→ 70.000 / 100 = 700 batch var
→ 1 Epoch = 700 adım
```

| Batch Size | Bellek | Hız | Öğrenme kalitesi |
|------------|--------|-----|------------------|
| Küçük (8-32) | Az | Yavaş | Gürültülü ama genelleyici |
| Büyük (256-512) | Çok | Hızlı | Stabil ama bazen overfit |

---

## Overfitting

Model eğitim verisini "ezberler" ama yeni verilerde başarısız olur.

```
Train Accuracy:      %99
Validation Accuracy: %65  ← Büyük fark = Overfitting!
```

**Benzetme:** Sınav sorularını ezberleyip sınavı geçmek ama farklı bir soru sorulunca cevap verememek.

**Çözüm yolları:**
- Daha fazla veri topla
- Dropout ekle (bazı nöronları rastgele kapat)
- Daha küçük model kullan
- Erken durdur (Early Stopping)

---

## Özet — Büyük Resim

```
Veri
  ↓
Train / Validation / Test'e böl
  ↓
Model seç
  ↓
[Epoch döngüsü]
  [Batch döngüsü]
    Forward Pass → Loss hesapla
    Backpropagation → Gradient hesapla
    Optimizer → Parametreleri güncelle
  [Epoch sonu] → Validation Loss kontrol et
  ↓
Test seti ile final değerlendirmesi
```
