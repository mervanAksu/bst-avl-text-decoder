/**
* @file         DosyadanOku.hpp
* @description  Veri dosyasini tamponlu okuyarak her satiri agaca aktaran ve cumleyi ureten sinif basligi.
* @course       1-B
* @assignment   2. Odev
* @date         05.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#ifndef DOSYADAN_OKU_HPP
#define DOSYADAN_OKU_HPP

#include <fstream>
#include "Cumle.hpp"
#include "IkiliAramaAgaci.hpp"

class DosyadanOku {
private:
    char* tampon;
    int tamponBoyutu;

    DosyadanOku(const DosyadanOku& diger);
    DosyadanOku& operator=(const DosyadanOku& diger);

    bool kaynakDosyayiAc(std::ifstream& giris, const char* ozelYol) const;
    void satiriTamamla(IkiliAramaAgaci& agac, Cumle& hedefCumle) const;

public:
    DosyadanOku();
    ~DosyadanOku();

    bool dosyadanCumleOlustur(const char* dosyaYolu, Cumle& hedefCumle);
};

#endif
