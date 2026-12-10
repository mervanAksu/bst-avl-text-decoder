/**
* @file         AgacDugum.cpp
* @description  Ikili arama agaci dugumu sinifinin kaynak dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         02.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "AgacDugum.hpp"

AgacDugum::AgacDugum(int deger, int dugumDerinligi)
    : sayi(deger), derinlik(dugumDerinligi), bolenAgaci(0), sol(0), sag(0) {
    bolenAgaci = new BolenAvlAgaci();
    bolenAgaci->sayininBolenleriyleDoldur(deger);
}

AgacDugum::~AgacDugum() {
    delete bolenAgaci;
    bolenAgaci = 0;
}

int AgacDugum::sayiAl() const {
    return sayi;
}

int AgacDugum::derinlikAl() const {
    return derinlik;
}

int AgacDugum::avlYaprakSayisiAl() const {
    if (bolenAgaci == 0) {
        return 0;
    }
    return bolenAgaci->yaprakSayisiniHesapla();
}

AgacDugum* AgacDugum::solAl() const {
    return sol;
}

AgacDugum* AgacDugum::sagAl() const {
    return sag;
}

void AgacDugum::solAyarla(AgacDugum* yeniSol) {
    sol = yeniSol;
}

void AgacDugum::sagAyarla(AgacDugum* yeniSag) {
    sag = yeniSag;
}
