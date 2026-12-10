# BST & AVL Ağacı Tabanlı Metin Çözümleyici (C++)

`Data.txt` dosyasındaki sayı matrisini **İkili Arama Ağacı (BST)** ve her düğüm içine gömülü **AVL Ağacı** kullanarak işleyen, elde edilen sayısal değerleri ASCII karakterlerine dönüştürüp `Karakter → Kelime → Cümle` hiyerarşisiyle cümleye çeviren saf C++ (OOP) uygulaması.

Proje, **STL hazır veri yapıları (`vector`, `list`, `stack`, `string` vb.) ve şablon (`template`) kullanılmadan**, tamamen özel veri yapıları ve yinelemeli (*iterative*) ağaç algoritmalarıyla geliştirilmiştir.

---

## Algoritma Özeti

1. `Data.txt` dosyasındaki her satırdaki tam sayılar ($1 < x < 10000$) ayrı bir **İkili Arama Ağacına** (`IkiliAramaAgaci`) yerleştirilir.
2. Her BST düğümü (`AgacDugum`), kendi sayısının **1 ve kendisi hariç pozitif bölenlerini büyükten küçüğe** sırayla eklediği bir **AVL Ağacı** (`BolenAvlAgaci`) barındırır.
3. Her satır için **satır temsil sayısı** hesaplanır:
   $$\text{Satır Temsil Sayısı} = h_{\text{BST}} + \max(\text{AVL yaprak sayısı})$$
   - $h_{\text{BST}}$: İkili arama ağacının kenar cinsinden yüksekliği (tek düğümlü ağaç için `0`).
   - $\max(\text{AVL yaprak sayısı})$: O satırdaki BST düğümlerinin sahip olduğu AVL ağaçları arasındaki en yüksek yaprak sayısı.
4. Satır temsil sayısından ASCII karakteri elde edilir:
   - Değer `32` ise → boşluk karakteri (`' '`)
   - Değilse → `char(65 + (değer % 26))` (`A`–`Z`)
5. Boşluk karakterleri kelime sınırını belirler; `Karakter` düğümleri `Kelime` bağlı listelerini, `Kelime` düğümleri ise `Cumle` yapısını oluşturur ve sonuç ekrana yazdırılır.

---

## Öne Çıkan Teknik Özellikler

- **Sıfır Özyineleme (Stack-Overflow Korumalı):** Hem BST ekleme/dolaşma hem de AVL ekleme/dengeleme/yaprak sayma tamamen yinelemeli (*iterative*) olarak yazılmıştır. 9.998 derinlikli sıralı (bozuk) ağaçlarda dahi yığın taşması yaşanmaz.
- **$O(\sqrt{n})$ Azalan Bölen Çıkarımı:** Bölenler $2 \dots \sqrt{n}$ aralığında taranır; eşlenik büyük bölenler doğrudan, küçük bölenler ters sırayla eklenerek büyükten küçüğe ekleme kuralı bozulmadan yüksek hız sağlanır.
- **$O(1)$ Ek Bellekli Ağaç Temizleme:** Hem BST hem AVL yıkıcıları sol dalları sağa döndürerek düz zincire (*vine*) çevirip ek yığın belleği kullanmadan düğümleri serbest bırakır.
- **64 KB Tamponlu Dosya Okuma:** `std::string` veya `std::stringstream` olmadan ikili (*binary*) tampon üzerinden doğrudan tam sayı ayrıştırması yapılır; her satır işlendikten hemen sonra ağaç belleği geri verilir.
- **Sıkı OOP ve Başlık/Kaynak Ayrımı:** Tüm sınıfların `.hpp` ve `.cpp` dosyaları ayrılmıştır; başlık dosyalarında metot gövdesi bulunmaz.

---

## Proje Yapısı

```text
.
├── include/               # Başlık dosyaları (.hpp)
│   ├── AgacDugum.hpp
│   ├── BolenAvlAgaci.hpp
│   ├── BolenDugum.hpp
│   ├── Cumle.hpp
│   ├── DosyadanOku.hpp
│   ├── DugumYigini.hpp
│   ├── IkiliAramaAgaci.hpp
│   ├── Karakter.hpp
│   └── Kelime.hpp
├── src/                   # Kaynak dosyaları (.cpp)
│   ├── AgacDugum.cpp
│   ├── BolenAvlAgaci.cpp
│   ├── BolenDugum.cpp
│   ├── Cumle.cpp
│   ├── DosyadanOku.cpp
│   ├── DugumYigini.cpp
│   ├── IkiliAramaAgaci.cpp
│   ├── Karakter.cpp
│   ├── Kelime.cpp
│   └── main.cpp
├── lib/                   # Derleme sırasında oluşan nesne dosyaları (.o)
├── bin/                   # Çalıştırılabilir dosya (program.exe)
├── doc/                   # Proje raporu (Rapor.pdf)
├── Data.txt               # Örnek girdi veri dosyası
├── benioku.txt            # Kısa kullanım notu
└── makefile               # MinGW derleme ve çalıştırma dosyası
```

---

## Sınıf Mimarisi

| Sınıf | Sorumluluğu |
| --- | --- |
| `BolenDugum` | AVL ağacı düğümü (bölen değeri, yükseklik, sol/sağ çocuk işaretçileri). |
| `BolenAvlAgaci` | Yinelemeli AVL ekleme, LL/RR/LR/RL dengeleme, $O(\sqrt{n})$ bölen çıkarımı ve yaprak sayımı. |
| `AgacDugum` | BST düğümü; sayı, kök derinliği ve düğüme ait dinamik `BolenAvlAgaci` nesnesini tutar. |
| `DugumYigini` | Şablonsuz, dinamik dizi tabanlı özel `AgacDugum*` yığın yapısı. |
| `IkiliAramaAgaci` | Satır bazlı BST; tek geçişte yükseklik ve azami AVL yaprak sayısını hesaplar. |
| `Karakter` | Satır temsil sayısından ASCII karakterini hesaplar ve `Kelime` içinde düğüm olur. |
| `Kelime` | `Karakter` nesnelerini tek yönlü bağlı listede $O(1)$ sona eklemeyle saklar. |
| `Cumle` | Boşluklarla ayrılan `Kelime` nesnelerini zincirler ve cümleyi ekrana yazar. |
| `DosyadanOku` | 64 KB tamponlu dosya okuyucu ve satır bazlı ağaç analiz yöneticisi. |

---

## Derleme ve Çalıştırma

Proje **MinGW GCC (`g++`)** ve **`mingw32-make`** ile Windows üzerinde test edilmiştir.

```bash
mingw32-make
```

Komut çalıştırıldığında:
1. `src/*.cpp` dosyaları `lib/*.o` olarak derlenir.
2. `bin/program.exe` oluşturulur.
3. Program otomatik olarak proje kökündeki `Data.txt` dosyasını okuyup çözümlenen cümleyi ekrana yazar.

Farklı bir veri dosyasıyla çalıştırmak için:

```bash
bin\program.exe yol/ornek_veri.txt
```

---

## Örnek Performans Testleri (MinGW GCC 6.3.0)

| Senaryo | Veri Boyutu | Süre | Sonuç |
| --- | --- | --- | --- |
| Örnek `Data.txt` | 29 satır, 68,8 KB (en büyük $h = 962$) | 83,8 ms | Doğru cümle üretildi |
| Bozuk (Skewed) BST | 9.998 artan + 9.998 azalan sayı ($h = 9997$) | 574,5 ms | Yığın taşması yok |
| Tüm Sayılar AVL Doğrulaması | `2..9999` (9.998 satır) | 91,0 ms | %100 eşleşme |
| Büyük Dosya Stres Testi | 500 satır × 1.000 sayı (2,45 MB) | 1,10 sn | Sabit bellek, hatasız |
