CREATE DATABASE OgrenciDersSistemi;
GO
USE OgrenciDersSistemi;
GO

-- Öðrenciler Tablosu
CREATE TABLE Ogrenciler (
    OgrenciID INT PRIMARY KEY IDENTITY(1,1),
    Ad NVARCHAR(50),
    Soyad NVARCHAR(50),
    Bolum NVARCHAR(100)
);

-- Dersler Tablosu
CREATE TABLE Dersler (
    DersID INT PRIMARY KEY IDENTITY(1,1),
    DersAdi NVARCHAR(100),
    Kredi INT
);

-- Öðrenci ve Dersleri baðlayan iliþki tablosu (Çoka Çok Ýliþki)
CREATE TABLE Kayitlar (
    KayitID INT PRIMARY KEY IDENTITY(1,1),
    OgrenciID INT FOREIGN KEY REFERENCES Ogrenciler(OgrenciID),
    DersID INT FOREIGN KEY REFERENCES Dersler(DersID)
);

-- Örnek Veri Ekleme
INSERT INTO Ogrenciler (Ad, Soyad, Bolum) VALUES ('Ali', 'Yýlmaz', 'Bilgisayar Mühendisliði');
INSERT INTO Dersler (DersAdi, Kredi) VALUES ('Nesne Yönelimli Programlama', 4);
INSERT INTO Kayitlar (OgrenciID, DersID) VALUES (1, 1);