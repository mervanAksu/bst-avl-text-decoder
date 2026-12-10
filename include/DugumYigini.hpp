/**
* @file         DugumYigini.hpp
* @description  Ikili arama agacini yinelemeli dolasmak icin sablonsuz ozel yigin sinifinin baslik dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         02.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef DUGUM_YIGINI_HPP
#define DUGUM_YIGINI_HPP

#include "AgacDugum.hpp"

class DugumYigini {
private:
    AgacDugum** elemanlar;
    int kapasite;
    int tepe;

    DugumYigini(const DugumYigini& diger);
    DugumYigini& operator=(const DugumYigini& diger);

    void kapasiteyiGenislet();

public:
    DugumYigini();
    ~DugumYigini();

    void ekle(AgacDugum* dugum);
    AgacDugum* cikar();
    bool bosMu() const;
};

#endif
