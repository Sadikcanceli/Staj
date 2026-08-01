"""
PyTorch vs TensorFlow — Kişisel Benchmark Scripti
====================================================
Kullanım:
  python framework_benchmark.py --framework pytorch
  python framework_benchmark.py --framework tensorflow
  python framework_benchmark.py --framework both

Gereksinimler:
  pip install torch torchvision tensorflow
"""

import argparse
import time

# ─── PyTorch Benchmark ─────────────────────────────────────────────────────


def pytorch_benchmark(epochs: int = 5, batch_size: int = 64):
    import warnings
    warnings.filterwarnings("ignore")

    import torch
    import torch.nn as nn
    import torch.optim as optim
    import torchvision
    import torchvision.transforms as transforms

    # ── Model Tanımı ──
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

    # ── Cihaz Seçimi ──
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    print(f"\n[PyTorch] Kullanılan cihaz: {device}")
    if device.type == "cuda":
        print(f"[PyTorch] GPU: {torch.cuda.get_device_name(0)}")
        torch.backends.cudnn.benchmark = True

    # ── Veri Yükleme ──
    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((0.5, 0.5, 0.5), (0.5, 0.5, 0.5))
    ])
    trainset = torchvision.datasets.CIFAR10(
        root='./data', train=True, download=True, transform=transform
    )
    loader = torch.utils.data.DataLoader(
        trainset, batch_size=batch_size, shuffle=True,
        num_workers=2, pin_memory=(device.type == "cuda")
    )

    # ── Eğitim ──
    model      = BasitCNN().to(device)
    optimizer  = optim.Adam(model.parameters(), lr=0.001)
    kayip_fonk = nn.CrossEntropyLoss()

    print(f"[PyTorch] Eğitim başlıyor... ({epochs} epoch, batch_size={batch_size})\n")
    if device.type == "cuda":
        torch.cuda.synchronize()

    start = time.time()
    for epoch in range(epochs):
        toplam_kayip = 0.0
        for veri, etiket in loader:
            veri, etiket = veri.to(device), etiket.to(device)
            optimizer.zero_grad()
            cikis = model(veri)
            kayip = kayip_fonk(cikis, etiket)
            kayip.backward()
            optimizer.step()
            toplam_kayip += kayip.item()
        print(f"  Epoch [{epoch+1}/{epochs}] | Ort. Kayıp: {toplam_kayip/len(loader):.4f}")

    if device.type == "cuda":
        torch.cuda.synchronize()

    sure = time.time() - start
    print(f"\n[PyTorch] Toplam süre: {sure:.2f} saniye")
    return sure


# ─── TensorFlow Benchmark ──────────────────────────────────────────────────


def tensorflow_benchmark(epochs: int = 5, batch_size: int = 64):
    import tensorflow as tf
    from tensorflow.keras import layers, models, datasets

    # ── GPU Ayarı ──
    gpus = tf.config.list_physical_devices('GPU')
    if gpus:
        for gpu in gpus:
            tf.config.experimental.set_memory_growth(gpu, True)
        device_name = f"GPU ({len(gpus)} adet)"
    else:
        device_name = "CPU"
    print(f"\n[TensorFlow] Kullanılan cihaz: {device_name}")

    # ── Veri Yükleme ──
    (x_train, y_train), _ = datasets.cifar10.load_data()
    x_train = (x_train / 127.5) - 1.0   # [-1, 1] normalizasyonu

    # ── Model Tanımı ──
    model = models.Sequential([
        layers.Conv2D(32, (3, 3), activation='relu', padding='same',
                      input_shape=(32, 32, 3)),
        layers.MaxPooling2D((2, 2)),
        layers.Conv2D(64, (3, 3), activation='relu', padding='same'),
        layers.MaxPooling2D((2, 2)),
        layers.Flatten(),
        layers.Dense(64, activation='relu'),
        layers.Dense(10)
    ])
    model.compile(
        optimizer='adam',
        loss=tf.keras.losses.SparseCategoricalCrossentropy(from_logits=True),
        metrics=['accuracy']
    )

    # ── Eğitim ──
    print(f"[TensorFlow] Eğitim başlıyor... ({epochs} epoch, batch_size={batch_size})\n")
    start = time.time()
    model.fit(x_train, y_train, epochs=epochs, batch_size=batch_size, verbose=1)
    sure = time.time() - start
    print(f"\n[TensorFlow] Toplam süre: {sure:.2f} saniye")
    return sure


# ─── Ana Program ───────────────────────────────────────────────────────────


def main():
    parser = argparse.ArgumentParser(description="PyTorch vs TensorFlow Benchmark")
    parser.add_argument(
        "--framework",
        choices=["pytorch", "tensorflow", "both"],
        default="both",
        help="Hangi framework(ler) test edilsin?"
    )
    parser.add_argument("--epochs",     type=int, default=5,  help="Epoch sayısı")
    parser.add_argument("--batch_size", type=int, default=64, help="Batch büyüklüğü")
    args = parser.parse_args()

    sonuclar = {}

    print("=" * 60)
    print("  PyTorch vs TensorFlow — Framework Benchmark")
    print("=" * 60)
    print(f"  Veri Seti : CIFAR-10 (50.000 eğitim görüntüsü)")
    print(f"  Epoch     : {args.epochs}")
    print(f"  Batch Size: {args.batch_size}")
    print("=" * 60)

    if args.framework in ("pytorch", "both"):
        pt_sure = pytorch_benchmark(args.epochs, args.batch_size)
        sonuclar["PyTorch"] = pt_sure

    if args.framework in ("tensorflow", "both"):
        tf_sure = tensorflow_benchmark(args.epochs, args.batch_size)
        sonuclar["TensorFlow"] = tf_sure

    # ── Sonuç Özeti ──
    if len(sonuclar) > 1:
        print("\n" + "=" * 60)
        print("  SONUÇ ÖZETİ")
        print("=" * 60)
        for isim, sure in sorted(sonuclar.items(), key=lambda x: x[1]):
            print(f"  {isim:15s}: {sure:6.2f} saniye")
        kazanan = min(sonuclar, key=sonuclar.get)
        yavas   = max(sonuclar, key=sonuclar.get)
        fark    = sonuclar[yavas] / sonuclar[kazanan]
        print(f"\n  Kazanan: {kazanan} ({fark:.2f}x daha hızlı)")
        print("=" * 60)


if __name__ == "__main__":
    main()
