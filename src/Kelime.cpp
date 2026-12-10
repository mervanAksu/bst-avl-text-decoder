/**
* @file         Kelime.cpp
* @description  Kelime sinifinin karakter ekleme, ekrana yazdirma ve bellek temizleme metotlari.
* @course       1-B
* @assignment   2. Odev
* @date         04.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "Kelime.hpp"
#include <iostream>

Kelime::Kelime()
    : basKarakter(0), sonKarakter(0), uzunluk(0), sonraki(0) {
}

Kelime::~Kelime() {
    Karakter* gecici = basKarakter;
    while (gecici != 0) {
        Karakter* silinecek = gecici;
        gecici = gecici->sonrakiAl();
        delete silinecek;
    }
    basKarakter = 0;
    sonKarakter = 0;
    uzunluk = 0;
}

void Kelime::karakterEkle(Karakter* yeniKarakter) {
    if (yeniKarakter == 0) {
        return;
    }

    yeniKarakter->sonrakiAyarla(0);

    if (basKarakter == 0) {
        basKarakter = yeniKarakter;
        sonKarakter = yeniKarakter;
    } else {
        sonKarakter->sonrakiAyarla(yeniKarakter);
        sonKarakter = yeniKarakter;
    }
    ++uzunluk;
}

bool Kelime::bosMu() const {
    return basKarakter == 0;
}

int Kelime::uzunlukAl() const {
    return uzunluk;
}

void Kelime::yazdir() const {
    const Karakter* gecici = basKarakter;
    while (gecici != 0) {
        std::cout << gecici->simgeAl();
        gecici = gecici->sonrakiAl();
    }
}

Kelime* Kelime::sonrakiAl() const {
    return sonraki;
}

void Kelime::sonrakiAyarla(Kelime* yeniSonraki) {
    sonraki = yeniSonraki;
}
