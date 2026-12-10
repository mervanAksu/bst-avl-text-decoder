/**
* @file         IkiliAramaAgaci.hpp
* @description  Veri dosyasindaki her satiri temsil eden ikili arama agaci sinifinin baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         03.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef IKILI_ARAMA_AGACI_HPP
#define IKILI_ARAMA_AGACI_HPP

#include "AgacDugum.hpp"

class IkiliAramaAgaci {
private:
    AgacDugum* kok;

    IkiliAramaAgaci(const IkiliAramaAgaci& diger);
    IkiliAramaAgaci& operator=(const IkiliAramaAgaci& diger);

public:
    IkiliAramaAgaci();
    ~IkiliAramaAgaci();

    void ekle(int deger);
    bool bosMu() const;
    int yukseklikBul() const;
    int enYuksekAvlYaprakSayisi() const;
    int satirTemsilDegeriHesapla() const;
    void temizle();
};

#endif
