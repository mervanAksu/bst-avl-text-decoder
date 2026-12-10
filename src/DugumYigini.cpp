/**
* @file         DugumYigini.cpp
* @description  Agac dugumu isaretcileri icin dinamik dizi tabanli ozel yigin sinifi kaynak dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         02.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "DugumYigini.hpp"

DugumYigini::DugumYigini() : elemanlar(0), kapasite(64), tepe(0) {
    elemanlar = new AgacDugum*[kapasite];
}

DugumYigini::~DugumYigini() {
    delete[] elemanlar;
    elemanlar = 0;
}

void DugumYigini::kapasiteyiGenislet() {
    int yeniKapasite = kapasite * 2;
    AgacDugum** yeniDizi = new AgacDugum*[yeniKapasite];

    for (int i = 0; i < tepe; ++i) {
        yeniDizi[i] = elemanlar[i];
    }

    delete[] elemanlar;
    elemanlar = yeniDizi;
    kapasite = yeniKapasite;
}

void DugumYigini::ekle(AgacDugum* dugum) {
    if (tepe == kapasite) {
        kapasiteyiGenislet();
    }
    elemanlar[tepe] = dugum;
    ++tepe;
}

AgacDugum* DugumYigini::cikar() {
    if (tepe == 0) {
        return 0;
    }
    --tepe;
    return elemanlar[tepe];
}

bool DugumYigini::bosMu() const {
    return tepe == 0;
}
