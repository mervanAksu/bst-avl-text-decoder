/**
* @file         BolenDugum.hpp
* @description  AVL agaci icerisinde her bir bolen degerini tutan dugum sinifinin baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         01.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef BOLEN_DUGUM_HPP
#define BOLEN_DUGUM_HPP

class BolenDugum {
private:
    int deger;
    int yukseklik;
    BolenDugum* solDal;
    BolenDugum* sagDal;

public:
    explicit BolenDugum(int bolen);
    ~BolenDugum();

    int degerAl() const;
    int yukseklikAl() const;
    void yukseklikAyarla(int yeniYukseklik);

    BolenDugum* solAl() const;
    BolenDugum* sagAl() const;
    void solAyarla(BolenDugum* yeniSol);
    void sagAyarla(BolenDugum* yeniSag);

    bool yaprakMi() const;
};

#endif
