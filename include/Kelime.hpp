/**
* @file         Kelime.hpp
* @description  Karakter nesnelerinden olusan kelime veri yapisinin baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         04.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef KELIME_HPP
#define KELIME_HPP

#include "Karakter.hpp"

class Kelime {
private:
    Karakter* basKarakter;
    Karakter* sonKarakter;
    int uzunluk;
    Kelime* sonraki;

    Kelime(const Kelime& diger);
    Kelime& operator=(const Kelime& diger);

public:
    Kelime();
    ~Kelime();

    void karakterEkle(Karakter* yeniKarakter);
    bool bosMu() const;
    int uzunlukAl() const;
    void yazdir() const;

    Kelime* sonrakiAl() const;
    void sonrakiAyarla(Kelime* yeniSonraki);
};

#endif
