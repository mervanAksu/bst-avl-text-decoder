/**
* @file         Cumle.cpp
* @description  Cumle sinifinin karakterlerden kelime olusturma, listeleme ve yazdirma metotlari.
* @course       1-B
* @assignment   2. Odev
* @date         04.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "Cumle.hpp"
#include <iostream>

Cumle::Cumle()
    : ilkKelime(0), sonKelime(0), aktifKelime(0), kelimeSayisi(0) {
}

Cumle::~Cumle() {
    if (aktifKelime != 0) {
        delete aktifKelime;
        aktifKelime = 0;
    }

    Kelime* gecici = ilkKelime;
    while (gecici != 0) {
        Kelime* silinecek = gecici;
        gecici = gecici->sonrakiAl();
        delete silinecek;
    }

    ilkKelime = 0;
    sonKelime = 0;
    kelimeSayisi = 0;
}

void Cumle::aktifKelimeyiBagla() {
    if (aktifKelime == 0) {
        return;
    }

    if (aktifKelime->bosMu()) {
        delete aktifKelime;
        aktifKelime = 0;
        return;
    }

    aktifKelime->sonrakiAyarla(0);

    if (ilkKelime == 0) {
        ilkKelime = aktifKelime;
        sonKelime = aktifKelime;
    } else {
        sonKelime->sonrakiAyarla(aktifKelime);
        sonKelime = aktifKelime;
    }

    aktifKelime = 0;
    ++kelimeSayisi;
}

void Cumle::karakterIsle(Karakter* yeniKarakter) {
    if (yeniKarakter == 0) {
        return;
    }

    if (yeniKarakter->boslukMu()) {
        aktifKelimeyiBagla();
        delete yeniKarakter;
        return;
    }

    if (aktifKelime == 0) {
        aktifKelime = new Kelime();
    }
    aktifKelime->karakterEkle(yeniKarakter);
}

void Cumle::sonlandir() {
    aktifKelimeyiBagla();
}

void Cumle::yazdir() const {
    const Kelime* gecici = ilkKelime;
    while (gecici != 0) {
        gecici->yazdir();
        gecici = gecici->sonrakiAl();
        if (gecici != 0) {
            std::cout << ' ';
        }
    }
    std::cout << std::endl;
}

int Cumle::kelimeSayisiAl() const {
    return kelimeSayisi;
}

bool Cumle::bosMu() const {
    return ilkKelime == 0;
}
