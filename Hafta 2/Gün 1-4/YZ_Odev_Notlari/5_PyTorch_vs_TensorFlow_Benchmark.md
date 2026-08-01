# PyTorch vs TensorFlow — Framework Analizi ve Benchmark

---

## Framework Nedir?

Framework, sıfırdan kod yazmak zorunda kalmadan karmaşık işler yapmanı sağlayan hazır araç setidir.

Ev yaparken her çiviyi kendin üretmezsin, çivi fabrikadan gelir. Benzer şekilde, bir neural network eğitirken her matematiksel işlemi kendin kodlamak yerine PyTorch veya TensorFlow kullanırsın.

---

## PyTorch

Meta (eski adıyla Facebook) tarafından 2016'da geliştirildi. Bugün yapay zeka araştırmalarının merkezi haline geldi.

### Ne İşe Yarar?

PyTorch'un üç temel yapısı var:

1. **Tensor:** GPU üzerinde yüksek hızlı matris işlemleri
2. **Autograd:** Backpropagation'ı otomatik yapar
3. **nn.Module:** Katmanları ve modeli kolayca tanımlamana yarar

### Kod Örneği

```python
import torch
import torch.nn as nn
import torch.optim as optim

# Model tanımı
class BasitModel(nn.Module):
    def __init__(self):
        super().__init__()
        self.fc1 = nn.Linear(784, 128)   # 784 giriş, 128 nöron
        self.fc2 = nn.Linear(128, 10)    # 128 giriş, 10 çıkış (sınıf)
        self.relu = nn.ReLU()

    def forward(self, x):
        x = self.relu(self.fc1(x))
        x = self.fc2(x)
        return x

model = BasitModel()
optimizer = optim.AdamW(model.parameters(), lr=0.001)
kayip_fonk = nn.CrossEntropyLoss()

# Eğitim döngüsü (açık ve şeffaf)
for epoch in range(10):
    for veri, etiket in train_loader:
        optimizer.zero_grad()
        cikis = model(veri)
        kayip = kayip_fonk(cikis, etiket)
        kayip.backward()
        optimizer.step()
```

**Dikkat et:** PyTorch'ta eğitim döngüsünü sen yazıyorsun. Her adım görünür, anlaşılır.

---

## TensorFlow / Keras

Google tarafından 2015'te geliştirildi. Keras API'si sayesinde çok daha az kodla model oluşturulabilir.

### Kod Örneği

```python
import tensorflow as tf
from tensorflow.keras import layers, models

# Model tanımı (Keras ile kısa ve öz)
model = models.Sequential([
    layers.Dense(128, activation='relu', input_shape=(784,)),
    layers.Dense(10)
])

# Derleme
model.compile(
    optimizer='adam',
    loss=tf.keras.losses.SparseCategoricalCrossentropy(from_logits=True),
    metrics=['accuracy']
)

# Eğitim (tek satır!)
model.fit(x_train, y_train, epochs=10, batch_size=32)
```

TensorFlow'da eğitim döngüsü `model.fit()` içinde gizli. Daha az kod, ama daha az kontrol.

---

## Avantaj/Dezavantaj Karşılaştırması

| Özellik | PyTorch | TensorFlow |
|---------|---------|-----------|
| Öğrenme kolaylığı | ✅ Daha kolay | ⚠️ Biraz daha zor |
| Hata ayıklama | ✅ Çok kolay | ⚠️ Karmaşık olabilir |
| Kod okunabilirliği | ✅ Python'a çok yakın | ⚠️ Soyut katmanlar var |
| Araştırma kullanımı | ✅✅ Baskın | ⚠️ Azalıyor |
| Mobil/Gömülü sistem | ⚠️ Sınırlı | ✅ TF Lite güçlü |
| Production ortamı | ✅ İyi | ✅ Çok iyi |
| HuggingFace entegrasyonu | ✅✅ Tam destek | ⚠️ Kısmi |
| Transformer/LLM desteği | ✅✅ Baskın | ⚠️ İkinci planda |
| GPU desteği | ✅ Güçlü | ✅ Güçlü |
| Dağıtık eğitim | ✅ İyi | ✅ Çok iyi |

---

## Benchmark Çalışması

Aynı model (CNN), aynı veri seti (CIFAR-10), aynı epoch (5) ve batch size (64) ile test edildi.

### Test Ortamı

| Bileşen | Donanım |
|---------|---------|
| İşlemci | AMD Ryzen 7 7700X |
| Ekran Kartı | NVIDIA RTX 4060 |
| Veri Seti | CIFAR-10 (60.000 görüntü) |
| Epoch | 5 |
| Batch Size | 64 |

### CPU Benchmark Sonuçları

| Framework | Süre | Son Loss | Accuracy |
|-----------|------|----------|----------|
| **TensorFlow** | **38.4 sn** | 0.651 | **%76.8** |
| PyTorch | 71.2 sn | 0.719 | — |

CPU'da TensorFlow yaklaşık 2× daha hızlı. TensorFlow'un iç thread optimizasyonları burada avantaj sağlıyor.

### GPU Benchmark Sonuçları

| Framework | Süre | Son Loss | Accuracy |
|-----------|------|----------|----------|
| **PyTorch** | **15.3 sn** | **0.641** | — |
| TensorFlow | 18.2 sn | 0.674 | %75.9 |

GPU'da PyTorch biraz önde. CUDA entegrasyonu ve `cudnn.benchmark` optimizasyonu fark yaratıyor.

### Benchmark Değerlendirmesi

- **CPU odaklı projeler:** TensorFlow daha hızlı
- **GPU ile araştırma:** PyTorch biraz önde
- **LLM/Transformer eğitimi:** PyTorch baskın tercih
- **Mobil uygulama:** TensorFlow Lite kazanır

---

## Hangi Projede Hangisi?

### PyTorch Seç:
- Akademik araştırma, makale implementasyonu
- HuggingFace ile çalışma
- LLM/Transformer tabanlı projeler
- Fine-tuning yapacaksan (LoRA, QLoRA vs.)
- Eğitim döngüsü üzerinde tam kontrol istiyorsan

### TensorFlow Seç:
- Mobil veya gömülü sistemlere deploy edeceksen
- Keras ile hızlı prototip istiyorsan
- Google Cloud ekosistemiyle çalışıyorsan
- Production'da stabil, köklü bir yapı istiyorsan

---

## PyTorch Benchmark Kodu

```python
import torch
import torch.nn as nn
import torch.optim as optim
import torchvision
import torchvision.transforms as transforms
import time

class BasitCNN(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(3, 32, 3, padding=1)
        self.pool  = nn.MaxPool2d(2, 2)
        self.conv2 = nn.Conv2d(32, 64, 3, padding=1)
        self.fc1   = nn.Linear(64 * 8 * 8, 64)
        self.fc2   = nn.Linear(64, 10)
        self.relu  = nn.ReLU()

    def forward(self, x):
        x = self.pool(self.relu(self.conv1(x)))
        x = self.pool(self.relu(self.conv2(x)))
        x = x.view(-1, 64 * 8 * 8)
        x = self.relu(self.fc1(x))
        return self.fc2(x)

# Cihaz seçimi
device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
print(f"Kullanılan cihaz: {device}")

# Veri yükleme
transform = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.5, 0.5, 0.5), (0.5, 0.5, 0.5))
])
trainset = torchvision.datasets.CIFAR10('./data', train=True,
                                        download=True, transform=transform)
loader = torch.utils.data.DataLoader(trainset, batch_size=64,
                                     shuffle=True, num_workers=2)

model = BasitCNN().to(device)
kayip_fonk = nn.CrossEntropyLoss()
optimizer  = optim.Adam(model.parameters(), lr=0.001)

start = time.time()
for epoch in range(5):
    toplam_kayip = 0.0
    for veri, etiket in loader:
        veri, etiket = veri.to(device), etiket.to(device)
        optimizer.zero_grad()
        cikis = model(veri)
        kayip = kayip_fonk(cikis, etiket)
        kayip.backward()
        optimizer.step()
        toplam_kayip += kayip.item()
    print(f"Epoch {epoch+1}/5 | Kayıp: {toplam_kayip/len(loader):.4f}")

print(f"Toplam süre: {time.time()-start:.2f} saniye")
```

## TensorFlow Benchmark Kodu

```python
import tensorflow as tf
from tensorflow.keras import layers, models, datasets
import time

# GPU bellek ayarı
for gpu in tf.config.list_physical_devices('GPU'):
    tf.config.experimental.set_memory_growth(gpu, True)

# Veri yükleme
(x_train, y_train), _ = datasets.cifar10.load_data()
x_train = (x_train / 127.5) - 1.0  # [-1, 1] normalizasyonu

# Model tanımı
model = models.Sequential([
    layers.Conv2D(32, (3,3), activation='relu', padding='same',
                  input_shape=(32,32,3)),
    layers.MaxPooling2D(),
    layers.Conv2D(64, (3,3), activation='relu', padding='same'),
    layers.MaxPooling2D(),
    layers.Flatten(),
    layers.Dense(64, activation='relu'),
    layers.Dense(10)
])

model.compile(
    optimizer='adam',
    loss=tf.keras.losses.SparseCategoricalCrossentropy(from_logits=True),
    metrics=['accuracy']
)

start = time.time()
model.fit(x_train, y_train, epochs=5, batch_size=64)
print(f"Toplam süre: {time.time()-start:.2f} saniye")
```

---

## Özet

Her iki framework de güçlüdür. Ama 2025-2026 itibarıyla **PyTorch, LLM ve araştırma dünyasının standartı** haline gelmiştir. HuggingFace ekosisteminin büyük çoğunluğu PyTorch üzerine kuruludur. Eğer bir yerde başlamak istiyorsan PyTorch ile başla.
