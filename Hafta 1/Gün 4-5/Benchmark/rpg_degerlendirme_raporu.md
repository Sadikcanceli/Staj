# 🤖 AI Araçları C++ RPG Projesi Değerlendirme Raporu

Bu raporda dört farklı yapay zeka asistanı (**Claude**, **ChatGPT**, **Gemini**, **GitHub Copilot**) tarafından aynı *Terminal Tabanlı RPG Karakter ve Envanter Yöneticisi* görevi için üretilen projeler 100 puanlık teknik metrik ve 40 puanlık kullanıcı deneyimi (UX) metriklerine göre detaylı bir şekilde incelenmiştir.

---

## 📊 1. Teknik Değerlendirme (100 Puan)

Projelerin mimari yapısı, dosya düzeni, kod kalitesi, SOLID prensiplerine uyumu ve ekstra yetenekleri (logging, test, güvenlik vb.) aşağıda puanlanmıştır.

| Kategori | Puan | Claude | ChatGPT | Gemini | GitHub Copilot |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Proje Mimarisi** | 10 | 10 | 9 | 8 | 8 |
| **Dosya Yapısı** | 10 | 10 | 9 | 7 | 9 |
| **Kod Kalitesi** | 10 | 10 | 9 | 8 | 8 |
| **OOP Kullanımı** | 10 | 10 | 9 | 8 | 8 |
| **SOLID Prensipleri** | 10 | 10 | 9 | 8 | 8 |
| **Veritabanı (Save/Load)** | 5 | 5 | 5 | 4 | 3 |
| **Logging Sistemi** | 5 | 4 | 3 | 2 | 2 |
| **Exception Handling** | 5 | 4 | 4 | 3 | 2 |
| **Unit Testler** | 5 | 0 | 0 | 0 | 0 |
| **README & Dokümantasyon** | 5 | 5 | 5 | 4 | 2 |
| **Açıklama Kalitesi** | 10 | 9 | 9 | 7 | 4 |
| **Refactoring Önerileri** | 5 | 5 | 5 | 0 | 0 |
| **Güvenlik Önerileri** | 5 | 5 | 5 | 0 | 0 |
| **Performans Önerileri** | 5 | 5 | 5 | 0 | 0 |
| **TOPLAM** | **100** | **92** | **86** | **59** | **54** |

---

## 📈 2. Kullanıcı Deneyimi ve Pratiklik (40 Puan)

Teknik kalitenin ötesinde, projelerin son kullanıcı ve geliştirici açısından ne kadar anlaşılır ve pratik olduğu değerlendirilmiştir.

| Kategori | Puan | Claude | ChatGPT | Gemini | GitHub Copilot |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Kullanım Kolaylığı** | 10 | 10 | 9 | 8 | 7 |
| **Dokümantasyon Kalitesi** | 10 | 10 | 9 | 8 | 4 |
| **Arayüz (UI/CLI)** | 10 | 10 | 8 | 7 | 6 |
| **Hız / Üretkenlik** | 10 | 9 | 9 | 8 | 8 |
| **TOPLAM** | **40** | **39** | **35** | **31** | **25** |

---

## 🔍 3. Araçların Detaylı İncelemesi

### 🥇 1. Claude (131/140) - Şampiyon
Claude, saf C++17 sınırları içerisinde kalarak adeta kurumsal seviyede bir proje inşa etmeyi başardı. 
* **Artıları:** `models`, `managers`, `ui` gibi mükemmel klasör organizasyonu; OCP ve SRP gibi SOLID prensiplerinin birebir uygulanması; sıfırdan implemente edilen gelişmiş `JsonValue` sistemi ve Terminal UI (Konsol Arayüz) panellerinin modüler yapısı muazzamdı. 
* **Eksileri:** Bu kadar kapsamlı bir projede basit de olsa Unit Test eksikliği göze çarptı.

### 🥈 2. ChatGPT (121/140) - Güçlü Alternatif
ChatGPT, mimari kararlarını detaylı bir README ile açıklayan, Domain-Persistence-Presentation (Katmanlı Mimari) yapısını net bir şekilde uygulayan harika bir iş çıkardı.
* **Artıları:** Mimariyi UML diyagramlarıyla README dosyasına eklemesi büyük bir artı. Aynı Claude gibi kendi `SimpleJson` çözümünü yazıp hatasız (RAII ve unique_ptr ile) bir bellek yönetimi sundu.
* **Eksileri:** UI (Arayüz) kısmı tek bir sınıfa (ConsoleApp) sıkıştırılmış, daha fazla parçalanabilirdi.

### 🥉 3. Gemini (90/140) - Beklentiyi Karşılıyor
Gemini, çalışır durumda ve temiz bir OOP hiyerarşisi (Warrior, Mage, vb.) sunan Türkçe dokümantasyonlu yerli yerinde bir proje üretti.
* **Artıları:** Türkçe README'si ile projenin nasıl genişletilebileceğini (gelecekte yeni class nasıl eklenir vb.) çok iyi açıkladı. Factory pattern kullanımında başarılıydı.
* **Eksileri:** Dosya yapısı zayıf; tüm dosyalar doğrudan `src/` ve `include/` altında birikmiş, alt klasörlere (models, managers vb.) ayrılmamış. Kayıt sistemi olarak JSON yerine daha kısıtlı bir INI/Key-Value metin dosya yapısı kullanmış.

### ❌ 4. GitHub Copilot (79/140) - Yetersiz
Beklentilerin gerisinde kaldı. Görevi "çalışan asgari bir kod parçası üretmek" olarak algılayıp, mimari kaliteye veya sunuma önem vermedi.
* **Artıları:** `models` ve `managers` olarak klasör yapısını ayırmayı başardı.
* **Eksileri:** README dosyası sadece 28 satır ve hiçbir açıklama/tasarım kararı içermiyor. Kayıt sistemi son derece basit bir metin yazma aracı olarak bırakılmış. "Clean Code" veya "Özeleştiri" gibi ek becerilerden yoksundu.

---

## 🎯 4. Tercihim:

Araçların ürettikleri bu saf C++ projelerini sadece "çalışıyor mu?" diye değil; yazılım mühendisliği disiplinlerine (SOLID, Tasarım Desenleri, Modülerlik) ne kadar uygun oldukları açısından değerlendirdim.

**Claude** (131 puan) ve **ChatGPT** (121 puan) mimari açıdan diğerlerine göre fersah fersah öndeydi. Her ikisi de dış kütüphane kullanımının yasak (veya istenmiyor) olduğunu anlayıp C++ standart kütüphanesini ustalıkla kullanarak sıfırdan **JSON Parser** yazdılar. 

Özellikle **Claude**, yazdığı terminal arayüzünü bile `CharacterPanel`, `InventoryPanel` gibi ayrı UI bileşenlerine bölerek projeyi çok daha genişletilebilir ve profesyonel kıldı. ChatGPT ise özellikle README'ye eklediği mimari UML diyagramları ve JSON Schema açıklamaları ile iyi bir dokümantasyon dersi verdi.

Sonuç olarak; güncel, standartlara uyan, temiz kod (Clean Code) prensiplerini sonuna kadar kullanan ve projeyi modüler klasör yapılarıyla sunan **Claude**, bu görev için en büyük yardımcım olacaktır. Eğer Claude kullanılamıyorsa, neredeyse ona yakın bir performans sergileyen ChatGPT gözü kapalı tercih edilebilir.
