/**
* @file         Karakter.hpp
* @description  Satir temsil sayisindan uretilen ASCII karakterini temsil eden sinifin baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         04.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef KARAKTER_HPP
#define KARAKTER_HPP

class Karakter {
private:
    char simge;
    int temsilDegeri;
    Karakter* sonraki;

    Karakter(const Karakter& diger);
    Karakter& operator=(const Karakter& diger);

public:
    explicit Karakter(int satirTemsilSayisi);
    ~Karakter();

    char simgeAl() const;
    int temsilDegeriAl() const;
    bool boslukMu() const;

    Karakter* sonrakiAl() const;
    void sonrakiAyarla(Karakter* yeniSonraki);
};

#endif
