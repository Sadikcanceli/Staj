# Yapay Zeka Ödev Notları — Hafta 2

Bu klasör, yapay zeka temellerine giriş ödevinin notlarını ve kod dosyalarını içermektedir.

---

## Dosya Yapısı

```
YZ_Odev_Notlari/
│
├── 1_Istatistik_ve_YZ_Baglantisi.md       ← Olasılık/İstatistik ile YZ bağlantısı
├── 2_Notebook_Programlama.md              ← Hücre tabanlı programlama nedir?
├── 3_ML_Temelleri.md                      ← Model, Parametre, Loss, Train/Test/Val
├── 4_Deep_Learning_Temelleri.md           ← Neural Network, Weight, Backprop, Optimizer
├── 5_PyTorch_vs_TensorFlow_Benchmark.md  ← Framework karşılaştırması + Benchmark
├── 6_NLP_Token_Embedding_Transformer.md  ← NLP, Token, Embedding, Transformer mimarisi
├── 7_Attention_Is_All_You_Need.md        ← Makalenin önemi ve yarattığı devrim
├── 8_ML_Turleri.md                        ← Gözetimli/Gözetimsiz/Pekiştirmeli öğrenme
├── 9_LLM_Mimari_Analizi_Benchmark.md     ← GPT, Claude, Gemini, LLaMA mimari analizi
├── 10_HuggingFace_Ekosistemi.md           ← HuggingFace nedir, nasıl kullanılır?
└── benchmark_karsilastirma.py             ← PyTorch vs TensorFlow benchmark scripti
```

---

## Konular ve Kapsamı

### Bölüm 1 — İstatistik & Olasılık
Yapay zekanın neden istatistik üzerine kurulduğu. Ortalama, medyan, varyans, normalizasyon, veri dengesizliği ve olasılıksal tahminler.

### Bölüm 2 — Notebook Tabanlı Programlama
Jupyter ve Google Colab. Neden normal Python dosyası yerine notebook kullanıyoruz. Hangi projelerde tercih edilmeli.

### Bölüm 3 — ML Temelleri
Model ve parametre kavramları. Eğitim döngüsü. Loss fonksiyonları. Train/Validation/Test ayrımı. Batch, Epoch ve Overfitting.

### Bölüm 4 — Deep Learning
Neural Network yapısı. Layer, Weight, Forward Pass, Backpropagation. Gradient Descent ve Optimizer'lar (SGD, Adam, AdamW). Activation Functions (ReLU, GELU).

### Bölüm 5 — PyTorch vs TensorFlow
Her iki framework'ün özelliklerinin karşılaştırması. CIFAR-10 veri setinde CPU ve GPU benchmark sonuçları. Hangi projede hangisi tercih edilmeli.

### Bölüm 6 — NLP, Token, Embedding, Transformer
NLP nedir. Token ve Embedding kavramları. Transformer mimarisinin bileşenleri: Positional Encoding, Self-Attention, Multi-Head Attention, Q/K/V, Feed Forward Network, Layer Norm, Residual Connection, Token Prediction.

### Bölüm 7 — "Attention Is All You Need"
2017 makalesinin önemi. RNN/LSTM'in problemleri. Transformer'ın ne getirdiği. Devrimin neden büyük olduğu.

### Bölüm 8 — ML Türleri
Gözetimli öğrenme (Supervised). Gözetimsiz öğrenme (Unsupervised). Pekiştirmeli öğrenme (Reinforcement Learning). Her birinin kullanım alanları ve karşılaştırması. Modern LLM'lerin hangi türleri kullandığı.

### Bölüm 9 — LLM Mimari Analizi
GPT, Claude, Gemini, LLaMA, DeepSeek, Qwen, Grok, Mistral mimarilerinin karşılaştırması. Sparse MoE, Context Caching, Multi-Token Prediction, Compressed Attention, iRoPE, Early Fusion teknikleri. Benchmark sonuçları.

### Bölüm 10 — HuggingFace
HuggingFace ekosistemi. `transformers` kütüphanesiyle hızlı model kullanımı. Fine-tuning. Model takibi için kaynaklar.

---

## Benchmark Scriptini Çalıştırma

```bash
# Her iki framework'ü karşılaştır
python benchmark_karsilastirma.py --framework both

# Sadece PyTorch
python benchmark_karsilastirma.py --framework pytorch

# Özel ayarlarla
python benchmark_karsilastirma.py --framework both --epochs 10 --batch_size 32
```

---

## Yararlı Kaynaklar

| Kaynak | URL |
|--------|-----|
| PyTorch 60 Dakika Blitz | https://pytorch.org/tutorials/beginner/deep_learning_60min_blitz.html |
| HuggingFace Model Hub | https://huggingface.co/models |
| Open LLM Leaderboard | https://huggingface.co/spaces/open-llm-leaderboard/open_llm_leaderboard |
| "Attention Is All You Need" | https://arxiv.org/abs/1706.03762 |
| Google Colab | https://colab.research.google.com |
| Andrej Karpathy — Neural Networks | https://karpathy.ai/zero-to-hero.html |
