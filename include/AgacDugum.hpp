/**
* @file         AgacDugum.hpp
* @description  Ikili arama agacinin her bir dugumunu ve o dugume ait AVL agacini yoneten sinif basligi.
* @course       1-B
* @assignment   2. Odev
* @date         02.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef AGAC_DUGUM_HPP
#define AGAC_DUGUM_HPP

#include "BolenAvlAgaci.hpp"

class AgacDugum {
private:
    int sayi;
    int derinlik;
    BolenAvlAgaci* bolenAgaci;
    AgacDugum* sol;
    AgacDugum* sag;

    AgacDugum(const AgacDugum& diger);
    AgacDugum& operator=(const AgacDugum& diger);

public:
    AgacDugum(int deger, int dugumDerinligi);
    ~AgacDugum();

    int sayiAl() const;
    int derinlikAl() const;
    int avlYaprakSayisiAl() const;

    AgacDugum* solAl() const;
    AgacDugum* sagAl() const;
    void solAyarla(AgacDugum* yeniSol);
    void sagAyarla(AgacDugum* yeniSag);
};

#endif
