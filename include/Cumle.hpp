/**
* @file         Cumle.hpp
* @description  Kelime nesnelerinden olusan cumle veri yapisinin baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         04.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef CUMLE_HPP
#define CUMLE_HPP

#include "Kelime.hpp"

class Cumle {
private:
    Kelime* ilkKelime;
    Kelime* sonKelime;
    Kelime* aktifKelime;
    int kelimeSayisi;

    Cumle(const Cumle& diger);
    Cumle& operator=(const Cumle& diger);

    void aktifKelimeyiBagla();

public:
    Cumle();
    ~Cumle();

    void karakterIsle(Karakter* yeniKarakter);
    void sonlandir();
    void yazdir() const;

    int kelimeSayisiAl() const;
    bool bosMu() const;
};

#endif
