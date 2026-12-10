/**
* @file         BolenDugum.cpp
* @description  AVL agaci dugum sinifinin metot gerceklestirimleri.
* @course       1-B
* @assignment   2. Odev
* @date         01.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "BolenDugum.hpp"

BolenDugum::BolenDugum(int bolen)
    : deger(bolen), yukseklik(1), solDal(0), sagDal(0) {
}

BolenDugum::~BolenDugum() {
}

int BolenDugum::degerAl() const {
    return deger;
}

int BolenDugum::yukseklikAl() const {
    return yukseklik;
}

void BolenDugum::yukseklikAyarla(int yeniYukseklik) {
    yukseklik = yeniYukseklik;
}

BolenDugum* BolenDugum::solAl() const {
    return solDal;
}

BolenDugum* BolenDugum::sagAl() const {
    return sagDal;
}

void BolenDugum::solAyarla(BolenDugum* yeniSol) {
    solDal = yeniSol;
}

void BolenDugum::sagAyarla(BolenDugum* yeniSag) {
    sagDal = yeniSag;
}

bool BolenDugum::yaprakMi() const {
    return (solDal == 0) && (sagDal == 0);
}
