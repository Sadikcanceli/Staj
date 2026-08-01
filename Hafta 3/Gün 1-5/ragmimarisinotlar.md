
# Bölüm 1 ML Mühendisi ve Aİ Mühendisi Farkı ve Aİ Mühendisinin önemi 

Ml Mühendisi bir modeli eğitmek için gereken verileri toplamak temizlemek oluşturulacak modelin mimarisini kurmak ve belirlemek matematiksel hesaplamalarını yapmakla görevli mühendislik alanı 

Aİ Mühendisi ise elindeki eğitilmiş modeli alarak onu bir yazılım ürününe donüştürecek gerekli yapıyı kurar rag mimarisi langchain gibi yapılarla kullanıcıya gidecek hale getirir

bu yönüylede Aİ mühendisinin önemi sıfırdan model oluşturup onu eğitmek yerine elindeki hazır modeli alıp kullanılabilir bir uygulamaya dönüştürmek mesela iş hayatında çalışan kişiler için mailleri otomatik olarak inceleyen okuyan ve bunlara uygun bir cevap oluşturup kullanıcıya öneride bulunan bir yapay zeka destekli uygulama fikrimiz olsun Aİ Mühendisi zaten milyarlarca veri ile eğitilmiş hazır bir modeli alıp onu uygulamaya bğlar modelin kullanıcının maillerini doğru şekilde okumasını okduğu mailleri gelen kişilere göre ayırmasını sağlar kullanıcıya sunduğu öneri maillerde kullanıcı bir değişiklik komutu verdiğinde bunu sallamadan doğru şekilde de değiştirmesi ve kullanıcıya sunması gibi işleri yapmasını sağlar 


# Bölüm 2 Temel Kavramlar ve AI Mimarisi

Dar Ai (ANİ) şuan kullandığımız ChatGPT Gemini gibi araçlarıda kapsayan kısım bu tür yapay zekalar özel olarak eğitildiği tek bir alan üzerinde uzlanlaşmış ve kendi alanı dışındaki konularda pek bir yetkinliği olmayan modellerdir 

Genel Yapay Zeka (AGI) teorik olarak bir insanın yapabileceği herhangi bir görevi bir insan kadar iyi anlayıp öğrenip çözebilecek uygulayabilecek yapay zekadır ama AGI ye ulaşmamızın önündeki bazı teknik engeller var mesela

İnsanların doğuştan sahip olduğu düşünme akılyürütme sağduyu gibi özellikleri bir bilgisayara kodlamak hala yapılması çok zor bir iş ve modelin bununla birlikte her farklı konu için uzmanlığını ve sağduyusunu hatasız bir şekilde yeni sohbete aktarması gerekiyor 

ayrıca bir insan beyni 20 watt gibi çok küçük bir enerji ile bütün işlerini yapabilirken şuanki yapay zeka modelleri bile megawattlarca enerji tüketiyor AGI gibi bir model için gereken enerji miktarı inanılmaz fazla ve maliyetli olur 

Vektör Temsilleri ve Vektör Veritabanları (Embeddings & Vector DBs)
Bilgisayarlar aslında metinleri veya kelimeleri anlamazlar, sadece sayılardan anlarlar. Embedding (vektörleştirme) işlemi de tam olarak bu işe yarıyor; metinleri veya verileri alıp yüksek boyutlu bir uzayda sayısal dizilere yani vektörlere dönüştürüyor[cite: 1]. Bu sayede birbirine anlamsal olarak benzeyen kelimeler veya belgeler bu sayısal uzayda birbirine yakın duruyor.

Geleneksel veritabanları kelimesi kelimesine arama yapar, yani birebir eşleşme arar[cite: 1]. Ama Vektör Veritabanları (Pinecone, ChromaDB, Qdrant vb.) çalışma prensibi olarak anlamsal benzerlik (similarity search) araması yapar[cite: 1]. Sen "motorlu taşıt" diye aratsan bile, bunun vektör karşılığını alıp uzayda ona en yakın olan "araba" veya "motosiklet" vektörlerini bulup sana getirir. 

Eğitim vs. Çıkarım (Training vs. Inference)
Model Eğitimi (Training) aşaması, yapay zekanın verileri görerek kendi parametrelerini ayarladığı, yani tabiri caizse işi öğrendiği kısımdır[cite: 1]. Bu süreç devasa donanım güçleri (GPU'lar) gerektirir, uzun sürer ve donanım ile işlem maliyeti açısından çok pahalıdır[cite: 1].

Çıkarım (Inference) aşaması ise modelin eğitiminin bitip artık kullanıcıdan gelen isteklere veya sorulara cevap ürettiği (kullanım) aşamasıdır[cite: 1]. Bu aşamada artık ağırlıklar güncellenmez. Çıkarım aşaması, eğitim aşamasına göre donanım açısından çok daha az işlem gücü gerektirir ve maliyeti düşüktür[cite: 1]. Burada asıl odaklanılan nokta, sistemi verimli çalıştırıp kullanıcıya hızlı bir şekilde yanıt verebilmektir.


# Bölüm 3 İleri Düzey Teknikler ve Uygulamalar

İnce Ayar (Fine-tuning)
Eğitilmiş bir modeli alıp belirli bir alanda (örneğin hukuk veya tıp) uzmanlaşması için ağırlıklarını güncelleyerek yeniden eğitmeye fine-tuning diyoruz[cite: 1]. Avantajı, modelin konuşma tarzını, formatını veya o sektöre özel jargonunu kökten değiştirebilmesidir[cite: 1]. Ancak çok ciddi bir dezavantajı var: Veri hazırlaması zahmetli ve donanım açısından maliyetlidir[cite: 1]. RAG yöntemi ile karşılaştırırsak; eğer amacımız modelin sadece güncel şirket verilerini veya spesifik belgeleri bilmesi ise RAG kullanmak çok daha mantıklı ve ucuzdur. Fine-tuning daha çok modele yeni bir "yetenek" veya "davranış" kazandırmak istediğimizde, RAG ise modele yeni "bilgi" vermek istediğimizde tercih edilmelidir[cite: 1].

Yapay Zeka Ajanları (AI Agents)
Sadece soru-cevap yapan sistemler (reaktif modeller), sen soru sorduğunda sadece metin üretip beklerler[cite: 1]. Otonom AI Ajanları (Autonomous Agents) ise hedefe ulaşmak için kendi başına karar verebilen, plan yapabilen ve dış dünyadaki araçları (tool) kullanabilen sistemlerdir[cite: 1]. Örneğin, standart bir modele "bana video oluştur" dersin sadece metin veya kod verir. Ama bir otonom ajana gerekli yetkileri verirsen, gidip n8n gibi otomasyon araçlarını tetikler, arka planda node.js üzerinden çalışan lokal sistemlere bağlanıp oluşturduğu videoları otomatik olarak YouTube'a yükleyecek aksiyonları bizzat alabilir. Reaktif bir sistemden otonom ajana geçiş süreci, modelin bu tarz dış araçları kullanabilme yeteneği kazanması ve eylemlerinin sonucunu değerlendirip kendini düzeltebilmesi ile başlar[cite: 1].

İstem ve Bağlam Mühendisliği (Prompt & Context Engineering)
İstem Mühendisliği (Prompt Engineering), yapay zekadan en doğru çıktıyı almak için ona verdiğimiz komutları optimize etmektir[cite: 1]. Mesela modelin kafasına göre çeviriler yapmasını engellemek, kodlardaki etiketleri veya değişkenleri kesin bir kurala bağlayıp sadece İngilizce dilinde çıktı vermesini sağlayacak sıkı sınırlandırmalar yazmak istem mühendisliğine girer. 

Bağlam Mühendisliği (Context Engineering) ise modelin girdi kapasitesini ve kısıtlı bellek yapısını yönetmektir[cite: 1]. Modellerin bir kerede okuyabileceği maksimum bir jeton (token) sınırı vardır. Bağlam mühendisliğinde amaç, gereksiz verileri eleyerek modelin hafızasını şişirmeden, sadece soruyu çözmek için en gerekli ve en alakalı metin parçalarını o sınırlı pencereye sığdırmaktır[cite: 1].  


# Bölüm 4 Bilgi Getirme ve Üretim (RAG Mimarileri ve Araştırması)

A. RAG Çeşitleri ve Mimari Farklar

Klasik Yaklaşımlardan Gelişmiş Yapılara
Standart (Naive) RAG mantığı düz bir boru hattıdır: Metni parçala, vektörleştir, veritabanında ara ve LLM'e verip ürettir[cite: 1]. Ancak bu yapıda tıkanıklıklar olur; mesela kullanıcı soruyu eksik sorarsa alakasız metinler gelir. Advanced (Gelişmiş) RAG sistemleri arama öncesine "Soruyu Yeniden Yazma" veya "Hipotetik Cevap Üretme" gibi katmanlar ekleyerek soruyu zenginleştirir[cite: 1]. Arama sonrasında ise gelen onlarca metin parçasını LLM'e vermeden önce "Yeniden Sıralama (Reranking)" ve "Bağlam Sıkıştırma" yaparak sadece en can alıcı kısımları modele sunar[cite: 1].

Veri Yapısına Göre Değişen RAG'ler
Vektör tabanlı RAG, verileri metin parçaları olarak sayısal uzayda tutar ve anlamsal yakınlığa bakar[cite: 1]. GraphRAG ise veri yapıları (data structures) dersindeki grafik mantığıyla çalışır; bilgileri düğümler (node) ve ilişkiler (edge) ile bir Bilgi Grafiği (Knowledge Graph) üzerine kurar[cite: 1]. Eğer veriler birbiriyle çok bağlantılıysa (örneğin devasa bir kod mimarisindeki fonksiyon ilişkileri veya şirket organizasyon şeması) GraphRAG olayları birbirine bağlamada çok büyük avantaj sağlar[cite: 1]. Multimodal RAG ise işi metinden çıkarıp; sistemin içine görselleri, tabloları ve ses verilerini de katarak bunların üzerinden arama yapabilen yapılardır[cite: 1].

Akış ve Mantık Odaklı RAG'ler
Corrective RAG (CRAG) ve Self-RAG sistemleri, kalite kontrolcüsü gibi çalışır. Veritabanından gelen veri yetersizse veya LLM'in ürettiği yanıt mantıksız/yanlışsa, sistem bunu kendi kendine fark eder (self-reflection) ve yanıtı dışarı vermeden düzeltir[cite: 1]. Agentic RAG ise kontrolü tamamen bir Yapay Zeka Ajanına bırakır[cite: 1]. Sabit bir akış yerine ajan, kullanıcının sorusuna göre yerel veritabanına mı bakması gerektiğine yoksa web araması mı yapması gerektiğine kendi karar verir[cite: 1]. Esnekliği çok yüksektir ama hızı yavaşlatabilir ve yönetimi daha zordur.

B. RAG'in Temel Teknik Bileşenleri

Metin Bölme (Chunking)
Uzun belgeleri LLM'e tek seferde veremeyeceğimiz için sabit boyutlu veya cümlesel parçalara ayırırız[cite: 1]. Burada örtüşme (overlap) payı bırakmak çok kritiktir. Örtüşme olmazsa, bir cümlenin veya fonksiyonun yarısı bir parçada diğer yarısı başka parçada kalabilir; overlap payı sayesinde parçalar birbirinin sonunu/başını biraz kapsar ve anlamsal kopukluk engellenir[cite: 1].

Benzerlik Metrikleri
Vektörler arasındaki yakınlığı (yani anlamsal benzerliği) ölçmek için kullandığımız matematiksel yöntemlerdir[cite: 1]:
* Kosinüs Benzerliği (Cosine Similarity): İki vektör arasındaki açıya bakar. Metinlerin uzunluklarından bağımsız olarak anlamsal yönleri aynı mı diye kontrol eder.
* İç Çarpım (Dot Product): Vektörlerin hem yönünü hem de büyüklüğünü hesaba katar.
* Öklid Uzaklığı (Euclidean Distance): Uzaydaki iki noktanın birbirine olan doğrudan fiziksel (kuş uçuşu) mesafesini ölçer.

Halüsinasyon Engelleme
Modelin kendi kendine bilgi uydurmasını engellemek için İstem (Prompt) yapısına kesin kurallar yazarız. Tıpkı kodlamada koşul (if-else) yazar gibi modele "Sadece sana verdiğim bağlamdaki (context) verileri kullan, eğer cevap orada yoksa kesinlikle 'Bilgi bulunamadı' de" diye kural koyarak modele sınır çizeriz[cite: 1].


# Bölüm 5 Örnekleme ve Çıktı Parametreleri (Sampling Parameters)

Büyük Dil Modelleri (LLM), arka planda aslında bir sonraki kelimenin ne olacağını tahmin eden devasa bir olasılık motorudur. Modelin bu tahminleri yaparken ne kadar "uslu ve kesin" veya ne kadar "yaratıcı ve dağınık" davranacağını aşağıdaki çıktı parametreleri ile kontrol ederiz. 

Görevde istenen parametrelerin yaratıcılığa, doğruluğuna ve tekrarlara etkisini gösteren karşılaştırma tablosu aşağıdadır[cite: 1]:

| Parametre | Görevi ve Çalışma Mantığı | Yaratıcılığa Etkisi | Doğruluğa Etkisi | Tekrarlara Etkisi |
| :--- | :--- | :--- | :--- | :--- |
| **Context (Bağlam Penceresi)** | Modelin tek seferde okuyup hafızasında tutabildiği maksimum veri (token) sınırıdır[cite: 1]. | Çok geniş bir bağlam penceresi, modele daha fazla detay sunarak daha zengin ve yaratıcı bir metin kurgulaması için alan açar. | En kritik faktördür. İyi yönetilmezse (bağlam aşılırsa) model başı unutur, uydurmaya (halüsinasyon) başlar. İdeal bağlam doğruluğu tavan yaptırır. | Geniş ve iyi yönetilmiş bir bağlam, modelin konuyu unutmadan uzun soluklu ilerlemesini ve tekrara düşmemesini sağlar. |
| **Temperature** | Çıktıdaki rastgelelik (randomness) seviyesini belirler[cite: 1]. | Değer yükseldikçe (örn. 0.9) model düşük ihtimalli kelimeleri seçmeye cesaret eder, metin daha çeşitli ve yaratıcı olur. | Düşük sıcaklık (örn. 0.1) modeli deterministik (kesin) yapar ve doğruluğu artırır. Yüksek sıcaklık ise halüsinasyon riskini çok artırır. | Düşük sıcaklıklarda model her seferinde en güvenli (en yüksek ihtimalli) kelimeyi seçeceği için sürekli kendini tekrar etme eğilimindedir. |
| **Top-K** | Sıradaki kelime seçilirken, sadece en yüksek olasılıklı 'K' adet kelimenin (örn. ilk 40) hesaba katılmasını sağlar[cite: 1]. | K değeri yüksek tutulursa modelin seçebileceği kelime havuzu genişler, bu da metne yaratıcılık katar. | K değeri düşük tutulursa model sadece en mantıklı kelimelere odaklanır, saçmalama riski azalır ve doğruluk korunur. | K değeri çok daraltılırsa (örn. Top-K=5) model dar bir kelime dağarcığına sıkışır ve ciddi tekrarlara düşebilir. |
| **Top-P (Nucleus)** | Seçilecek kelimelerin kümülatif olasılık toplamı 'P' değerine (örn. %90) ulaşana kadar havuzu dinamik olarak daraltır[cite: 1]. | Top-K'ya göre daha esnektir. Havuzu dinamik ayarladığı için cümleye çok daha doğal bir akıcılık ve yaratıcılık sağlar. | Olasılığı çok düşük (tamamen alakasız) kelimeleri hesaba katmadığı için metnin mantıksal doğruluğunu güvence altına alır. | Top-K ile benzer riskleri taşır; P değeri çok düşürülürse seçenekler azalacağından tekrar (loop) durumları yaşanabilir. |
| **Repetition Penalty (Tekrar Cezası)** | Daha önce kullanılmış kelimelerin tekrar seçilme olasılığını matematiksel olarak cezalandırıp düşüren katsayıdır[cite: 1]. | Modelin farklı kelimeler aramaya zorlanmasını (çeşitliliği) sağlar, böylece metne dolaylı bir renklilik katar. | Cezalandırma katsayısı çok yüksek tutulursa model sırf aynı kelimeyi kullanmamak için grameri ve cümlenin doğruluğunu bozabilir. | En temel amacı tam olarak budur: Modelin kendi etrafında dönmesini, takılmasını ve aynı kelimeleri tekrar etmesini engeller[cite: 1]. |