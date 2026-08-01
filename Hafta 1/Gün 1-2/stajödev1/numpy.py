import numpy as np

# 1. DİZİ (ARRAY) OLUŞTURMA VE TEMEL TİPLER
# 1 Boyutlu Dizi (Vektör) - Örn: Günlük protein alımı takibi
protein_alimi = np.array([120, 138, 145, 130, 140])

# 2 Boyutlu Dizi (Matris) - Örn: RPG Karakter İstatistikleri (Güç, Çeviklik, Zeka)
karakter_istatistikleri = np.array([
    [15.5, 12.0, 8.5],  # Şövalye 
    [10.0, 18.5, 14.0], # Hırsız 
    [8.0,  10.0, 20.0]  # Büyücü 
])

# 2. HAZIR DİZİ OLUŞTURMA FONKSİYONLARI
sifirlar_matrisi = np.zeros((3, 3))       # İçi 0 dolu 3x3 matris
birler_matrisi = np.ones((2, 4))          # İçi 1 dolu 2x4 matris
aralik_vektoru = np.arange(0, 100, 10)    # [0, 10, 20, ..., 90]
dogrusal_uzay = np.linspace(0, 1, 5)      # 0 ile 1 arasında eşit aralıklı 5 değer

# 3. DİZİ ÖZELLİKLERİ (Attributes)
boyut_bilgisi = karakter_istatistikleri.shape    # Çıktı (tuple): (3, 3)
toplam_eleman = karakter_istatistikleri.size     # Toplam eleman sayısı: 9
veri_tipi = karakter_istatistikleri.dtype        # Eleman tipi: float64
boyut_sayisi = karakter_istatistikleri.ndim      # Boyut (Eksen) sayısı: 2

# 4. TEMEL MATEMATİKSEL İŞLEMLER VE YAYILIM (Broadcasting)
# Örn: Günlük kalan makroları hesaplama
hedef_makrolar = np.array([150, 70, 250]) # Protein, Yağ, Karbonhidrat
alinan_makrolar = np.array([138, 65, 210])

kalan_makrolar = hedef_makrolar - alinan_makrolar # Çıktı: [12, 5, 40]
iki_kati_makrolar = alinan_makrolar * 2

# Broadcasting (Skaler bir değeri tüm diziye tek seferde uygulama)
kilo_kayitlari = np.array([135, 138, 140]) 
kilo_degisimleri = kilo_kayitlari - 130 # Her bir elemandan 130 çıkarır

# 5. İNDEKSLEME VE DİLİMLEME (Slicing)
sunucu_pingleri = np.array([24, 35, 18, 120, 45, 22])
ilk_ping = sunucu_pingleri[0]                   # Çıktı: 24
dilimlenmis_pingler = sunucu_pingleri[1:4]      # Çıktı: [35, 18, 120]
ters_pingler = sunucu_pingleri[::-1]            # Çıktı: [22, 45, 120, 18, 35, 24]

# 2 Boyutlu Dizi İndeksleme (karakter_istatistikleri üzerinden)
hirsiz_ceviklik = karakter_istatistikleri[1, 1] # 1. Satır, 1. Sütun -> 18.5
tum_gucler = karakter_istatistikleri[:, 0]      # Tüm satırlar, sadece 0. sütun

# 6. İSTATİSTİKSEL VE TOPLULAŞTIRMA FONKSİYONLARI
toplam_protein = np.sum(protein_alimi)
ortalama_protein = np.mean(protein_alimi)
maks_ping = np.max(sunucu_pingleri)

# Sütun/Satır bazlı toplulaştırma
en_yuksek_statlar = np.max(karakter_istatistikleri, axis=0) # axis=0 sütunlara bakar, her sütundaki en büyük değeri alır
    
# 7. BOYUT İŞLEMLERİ (Reshaping)
temel_dizi = np.arange(1, 10)         # [1, 2, ..., 9]
yeniden_sekillendirilmis = temel_dizi.reshape(3, 3) # 1 boyutlu 9 elemanlı diziyi 3x3'lük matrise çevirir