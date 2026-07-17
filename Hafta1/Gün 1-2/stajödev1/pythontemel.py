# 1. TEMEL VERİ TİPLERİ VE DEĞİŞKENLER
tam_sayi = 20
ondalik_sayi = 3.14
metin = "Yazilim"
durum = True

# 2. TEMEL VERİ YAPILARI (Koleksiyonlar)
# Liste (List): Değiştirilebilir, sıralı.
ogrenciler = ["Sadik", "Samet", "Serhat"]
ogrenciler.append("Yusuf") # Eleman ekleme

# Demet (Tuple): Değiştirilemez, sıralı.
koordinatlar = (40.7128, 74.0060)

# Küme (Set): Benzersiz elemanlardan oluşur, sırasızdır.
sayilar_kumesi = {1, 2, 3, 3, 4} # İçindeki 3 sadece bir kez tutulur.

# Sözlük (Dictionary): Anahtar-Değer (Key-Value) çiftleri tutar.
kullanici = {
    "isim": "Sadik",
    "yas": 21,
    "bolum": "Bilgisayar Mühendisliği"
}

# 3. KONTROL YAPILARI (Koşullu İfadeler)
puan = 75

if puan >= 90:
    harf_notu = "A"
elif puan >= 70:
    harf_notu = "B"
else:
    harf_notu = "C"

# 4. DÖNGÜLER (Loops)
# For Döngüsü (Koleksiyonlar üzerinde gezinmek veya belirli sayıda tekrar için)
for ogrenci in ogrenciler:
    # print(ogrenci)
    pass

for i in range(1, 5): # 1'den 4'e kadar (5 dahil değil) döner.
    pass

# While Döngüsü (Koşul doğru olduğu sürece çalışır)
sayac = 0
while sayac < 3:
    sayac += 1

# 5. FONKSİYONLAR (Functions)
def ortalama_hesapla(not1, not2):
    """İki notun ortalamasını hesaplar ve döndürür."""
    sonuc = (not1 + not2) / 2
    return sonuc

donen_deger = ortalama_hesapla(80, 90)

# 6. NESNE YÖNELİMLİ PROGRAMLAMA (OOP)
class Araba:
    # Yapıcı (Constructor) Metod: Nesne oluşturulurken ilk çağrılan fonksiyon
    def __init__(self, marka, model, yil):
        # Sınıfın özellikleri (Attributes/Properties)
        self.marka = marka
        self.model = model
        self.yil = yil
        self.hiz = 0

    # Sınıfa ait bir fonksiyon (Metod)
    def hizlan(self, artis_miktari):
        self.hiz += artis_miktari
    
    def bilgileri_goster(self):
        return f"{self.yil} {self.marka} {self.model} - Hız: {self.hiz} km/s"

# Sınıftan nesne (Object) türetme
benim_arabam = Araba("Toyota", "Corolla", 2023)

# Nesne metodlarını kullanma
benim_arabam.hizlan(50)
araba_bilgisi = benim_arabam.bilgileri_goster()
# print(araba_bilgisi) -> Çıktı: 2023 Toyota Corolla - Hız: 50 km/s