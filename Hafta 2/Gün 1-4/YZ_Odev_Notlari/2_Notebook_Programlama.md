# Hücre Tabanlı Programlama / Notebook Tabanlı Programlama

---

## Nedir?

Normal bir Python dosyasında kodu çalıştırmak istediğinde program baştan sona çalışır. Her değişiklikte her şeyi yeniden başlatman gerekir.

Notebook tabanlı programlama ise kodu **hücrelere** (cell) böler. Her hücre bağımsız olarak çalıştırılabilir.

---

## Neden Önemli?

Düşün ki 10 GB'lık bir veri setini işliyorsun:

**Normal kodla:**
```
Veri oku (3 dakika)
Veriyi temizle (2 dakika)
← Hata: Sütun adı yanlış
Baştan başla (3 dakika + 2 dakika = 5 dakika kayıp)
```

**Notebook ile:**
```
[Hücre 1] Veri oku         ✅ (3 dakika — bir kez çalıştır)
[Hücre 2] Veriyi temizle   ✅
[Hücre 3] Analiz           ← Hata: Sütun adı yanlış
           Sadece Hücre 3'ü düzelt ve tekrar çalıştır
           (15 saniye)
```

Zaman ve hesaplama kaynağı açısından devasa bir fark!

---

## Jupyter Notebook

En yaygın kullanılan notebook platformudur. Hücrelerde:
- Python kodu çalıştırılabilir
- Markdown metin yazılabilir
- Grafik/görsel gösterilebilir
- Sonuçlar kalıcı olarak saklanabilir

```python
# Hücre 1: Kütüphaneleri yükle
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
```

```python
# Hücre 2: Veriyi oku (bu hücreyi bir kez çalıştır, yeter)
df = pd.read_csv("buyuk_veri.csv")
print(df.shape)  # (1.000.000, 50)
```

```python
# Hücre 3: Analiz (bu hücreyi istediğin kadar değiştir)
df[df['yas'] > 30].groupby('sehir')['maas'].mean()
```

---

## Google Colab

Google'ın ücretsiz notebook servisi. Avantajı: ücretsiz GPU ve TPU desteği sunar. İnternet bağlantısı olan her yerden çalışılabilir.

| Özellik | Jupyter (Lokal) | Google Colab |
|---------|----------------|--------------|
| Kurulum | Gerekli | Gerekmiyor |
| GPU | Kendi donanımın | Ücretsiz (limitli) |
| Paylaşım | Manuel | Google Drive ile kolay |
| İnternet | Gerekmiyor | Gerekli |
| Veri gizliliği | Tam | Google sunucularında |

---

## Hangi Projelerde Kullanmalıyız?

### ✅ Notebook Kullan:
- **Veri analizi ve keşif (EDA):** Veri setini ilk defa incelerken
- **Model denemeleri:** Farklı modelleri karşılaştırırken
- **Araştırma ve prototipleme:** Fikri hızla test etmek için
- **Eğitim ve öğretim:** Sonuçları adım adım görmek için
- **Kaggle yarışmaları:** Hızlı iterasyon için

### ❌ Notebook Kullanma:
- **Production (canlı) sistemler:** API, web uygulamaları için `.py` dosyası kullan
- **Büyük ekip projeleri:** Git ile versiyon kontrolü zordur
- **Otomatik çalışan scriptler:** Scheduler/cron işleri için

---

## Özet

Notebook tabanlı programlama, yapay zeka ve veri bilimi projelerinde **keşif, deney ve öğrenme** aşamaları için mükemmeldir. Ama bir ürün geliştiriyorsan sonunda kodu temiz `.py` dosyalarına taşıman gerekir.

Jupyter veya Google Colab ile başlamak en mantıklı yol. Özellikle model eğitimi gibi uzun süren ve adım adım ilerlenen işler için notebook vazgeçilmezdir.
