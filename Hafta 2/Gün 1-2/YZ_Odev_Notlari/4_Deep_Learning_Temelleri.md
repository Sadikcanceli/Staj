# Derin Öğrenme Temelleri — Neural Network'ten Gradient Descent'e

---

## Neural Network Nedir?

Neural Network (Sinir Ağı), insan beynindeki nöron yapısından ilham alınan ama tamamen matematiksel olan bir yapıdır.

**Beyin ile karşılaştırma:**

| Biyoloji | Yapay Sinir Ağı |
|----------|----------------|
| Nöron | Node (düğüm) |
| Sinaptik bağlantı | Weight (ağırlık) |
| Sinyal iletimi | Forward Pass |
| Öğrenme | Backpropagation |

**Temel yapı:**
```
[Input Layer] → [Hidden Layer 1] → [Hidden Layer 2] → [Output Layer]

Giriş         Gizli katmanlar          Çıkış
(Ham veri)    (Özellik öğrenir)     (Tahmin/Karar)
```

---

## Layer (Katman) Nedir?

Her katman bir grup nörondan oluşur ve veriye belirli bir dönüşüm uygular.

**Bir görüntü sınıflandırma örneği:**
```
Layer 1 → Kenarları, çizgileri öğrenir
Layer 2 → Şekilleri, köşeleri öğrenir
Layer 3 → Kulak, göz gibi parçaları öğrenir
Layer 4 → "Bu bir kedi!" kararını verir
```

Katman sayısı arttıkça model daha karmaşık örüntüler öğrenebilir. Bu yüzden "**Deep** Learning" — derin öğrenme — deniliyor.

**Katman türleri:**
- **Dense/Linear:** Her nöron bir önceki katmandaki her nörona bağlı
- **Conv2D:** Görüntü işleme için, yerel örüntüleri öğrenir
- **LSTM/GRU:** Sıralı veri (metin, zaman serisi) için
- **Attention:** Transformer mimarisinin kalbi

---

## Weight (Ağırlık) Nedir?

Weight'ler, modelin öğrendiği en temel sayılardır. Her bağlantının bir ağırlığı vardır.

**Örnek — Kedi/Köpek ayırımı:**
```
Kulak puanlıysa (+0.9)  → Kedi ihtimali artar
Kanat varsa   (-0.8)   → Kedi ihtimali azalır
Kuyruk varsa  (+1.2)   → Kedi ihtimali artar
```

Eğitim başlangıcında bu değerler rastgeledir. Eğitim boyunca doğru değerlere doğru güncellenir.

**Önemli:** Model aslında ağırlıkları öğrenir. "Kedi" kavramı için özel bir şey yoktur — sadece hangi piksellerin hangi ağırlıkla kombine edileceği öğrenilir.

---

## Forward Pass

Modelin bir tahminde bulunma işlemidir. Veri girişten çıkışa doğru katmanları geçer.

```
Fotoğraf (piksel değerleri)
         ↓
    Layer 1 (ağırlıklar uygulanır)
         ↓
    Activation Function
         ↓
    Layer 2 (ağırlıklar uygulanır)
         ↓
    Activation Function
         ↓
    Output: [Kedi: 0.87, Köpek: 0.11, Kuş: 0.02]
```

---

## Backpropagation

Forward Pass'ten sonra model bir hata yapabilir. Backpropagation bu hatanın nereden geldiğini bulur.

**Benzetme:**

Bir futbol takımının kaybettiğini düşün. Antrenör:
- Kaleci mi hata yaptı?
- Defans mı yanlış konumlandı?
- Orta saha mı topu kaybetti?

Backpropagation da tam bunu yapar: hatayı geriye doğru takip ederek her parametrenin hata payını hesaplar.

```
Loss hesaplandı
      ↓
Çıkış katmanı → bu kadar hata payı var
      ↓
Gizli katman 2 → bu kadar hata payı var
      ↓
Gizli katman 1 → bu kadar hata payı var
      ↓
Her weight güncellenir
```

---

## Gradient Descent

Backpropagation "hangi yönde gitmeli" bilgisini verir. Gradient Descent ise bu bilgiyi kullanarak parametreleri günceller.

**Benzetme:**

Dağın tepesindeyken en aşağıya inmek istiyorsun. Etrafına bakıyorsun ve en dik inen yönü seçiyorsun. Her adımda bunu tekrar ediyorsun. Sonunda dibe ulaşıyorsun.

```
Loss = 100 (dağın tepesi)
Loss = 75
Loss = 50
Loss = 25
Loss = 5  (hedefe ulaştık!)
```

**Gradient:** Loss fonksiyonunun türevleri. Her parametrenin Loss'u hangi yönde artırıp azaltacağını gösterir.

**Learning Rate:**

```
Çok büyük learning rate → Zıplayıp durursun, hedefe ulaşamazsın
Çok küçük learning rate → Çok yavaş ilerlersin, yıllar sürer
```

---

## Optimizer

Gradient Descent'in farklı versiyonlarıdır. "Gradient bilgisi var, ama bunu nasıl kullanalım?" sorusuna cevap verirler.

### SGD (Stochastic Gradient Descent)
En basit hali. Bir veri örneği için gradient hesaplayıp parametreleri güncelle.
- ✅ Basit, hızlı
- ❌ Gürültülü, kararsız

### Adam (Adaptive Moment Estimation)
Günümüzde en yaygın kullanılan optimizer. Her parametre için öğrenme hızını otomatik ayarlar.
- ✅ Hızlı ve stabil
- ✅ Genellikle iyi sonuçlar verir

### AdamW
Transformer ve LLM dünyasının favorisi. Adam'a "Weight Decay" ekler — bu da overfitting'i azaltır.
- ✅ GPT, BERT, LLaMA gibi modellerde tercih edilir

### RMSProp
RNN tabanlı modellerde sıkça kullanılır.

```
Gradient Descent: "Bu yönde git"
Optimizer: "Tamam ama bu adım boyutu ile git"
```

---

## Activation Functions

Her katmandan sonra bir activation function uygulanır. Amacı: ağa **doğrusal olmayan** (non-linear) davranış kazandırmak.

**Neden gerekli?**

Eğer activation function olmasaydı:
```
Linear → Linear → Linear → Sonuç: Yine Linear
```

Tüm katmanlar birleşerek tek bir doğrusal fonksiyona dönüşürdü. Karmaşık örüntüler öğrenilemezdi.

### ReLU (Rectified Linear Unit)

```
f(x) = max(0, x)

Negatif → 0
Pozitif → kendisi

-5  → 0
 3  → 3
 0  → 0
```

- ✅ Basit ve hızlı
- ✅ Derin ağlarda iyi çalışır
- ❌ "Dead ReLU" problemi olabilir (nöronlar sıfırda takılabilir)

### GELU (Gaussian Error Linear Unit)

Modern Transformer modellerinin tercihidir. ReLU'nun aksine negatif değerleri tamamen sıfırlamaz, küçük bir kısmına izin verir.

```
ReLU:  "Ya hep ya hiç — negatifse sıfır"
GELU:  "Duruma göre — negatif olsa da belki küçük bir şeyler geçirebilir"
```

GPT-2, BERT, LLaMA gibi modellerde tercih edilir.

---

## Büyük Resim — Hepsi Bir Arada

```
Veri gelir
    ↓
[Forward Pass]
  Layer 1 → Weight × Giriş + Bias → Activation
  Layer 2 → Weight × Giriş + Bias → Activation
  ...
  Çıkış = Tahmin
    ↓
Loss hesapla (Tahmin vs Gerçek)
    ↓
[Backpropagation]
  Her weight'in Loss'a katkısını hesapla (Gradient)
    ↓
[Optimizer]
  Weight'leri güncelle
    ↓
Bir sonraki batch'e geç
    ↓
[Epoch sonu] Validation Loss kontrol et
```

Bu döngü, model yeterince iyi olana kadar veya belirlenen epoch sayısına ulaşana kadar devam eder.
