/**
* @file         BolenAvlAgaci.hpp
* @description  Bir sayinin 1 ve kendisi haric bolenlerini buyukten kucuge saklayan AVL agaci baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         01.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef BOLEN_AVL_AGACI_HPP
#define BOLEN_AVL_AGACI_HPP

#include "BolenDugum.hpp"

class BolenAvlAgaci {
private:
    BolenDugum* kok;

    BolenAvlAgaci(const BolenAvlAgaci& diger);
    BolenAvlAgaci& operator=(const BolenAvlAgaci& diger);

    int dalYuksekligi(const BolenDugum* dugum) const;
    int dengeDegeri(const BolenDugum* dugum) const;
    void yuksekligiYenile(BolenDugum* dugum);

    BolenDugum* sagaDondur(BolenDugum* eksen);
    BolenDugum* solaDondur(BolenDugum* eksen);
    BolenDugum* altAgaciDengele(BolenDugum* eksen);

public:
    BolenAvlAgaci();
    ~BolenAvlAgaci();

    void bolenEkle(int bolen);
    void sayininBolenleriyleDoldur(int anaSayi);
    int yaprakSayisiniHesapla() const;
    void temizle();
};

#endif
