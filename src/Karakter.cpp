/**
* @file         Karakter.cpp
* @description  Karakter sinifinin ASCII donusum ve baglantili liste isaretci metotlari.
* @course       1-B
* @assignment   2. Odev
* @date         04.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "Karakter.hpp"

Karakter::Karakter(int satirTemsilSayisi)
    : simge(' '), temsilDegeri(satirTemsilSayisi), sonraki(0) {
    if (satirTemsilSayisi == 32) {
        simge = static_cast<char>(32);
    } else {
        int kalan = satirTemsilSayisi % 26;
        if (kalan < 0) {
            kalan += 26;
        }
        simge = static_cast<char>(65 + kalan);
    }
}

Karakter::~Karakter() {
}

char Karakter::simgeAl() const {
    return simge;
}

int Karakter::temsilDegeriAl() const {
    return temsilDegeri;
}

bool Karakter::boslukMu() const {
    return simge == ' ';
}

Karakter* Karakter::sonrakiAl() const {
    return sonraki;
}

void Karakter::sonrakiAyarla(Karakter* yeniSonraki) {
    sonraki = yeniSonraki;
}
