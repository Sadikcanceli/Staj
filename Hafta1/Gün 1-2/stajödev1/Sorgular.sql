USE OgrenciDersSistemi;
GO

-- Öðrencinin aldýðý dersleri listeleyen SQL sorgusu
SELECT 
    O.Ad, 
    O.Soyad, 
    O.Bolum, 
    D.DersAdi, 
    D.Kredi
FROM Ogrenciler O
INNER JOIN Kayitlar K ON O.OgrenciID = K.OgrenciID
INNER JOIN Dersler D ON K.DersID = D.DersID;
