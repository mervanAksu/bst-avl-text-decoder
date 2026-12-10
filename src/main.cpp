/**
* @file         main.cpp
* @description  Data.txt dosyasindaki sayilardan ikili arama agaci ve AVL agaci kullanarak cumleyi olusturan ana program.
* @course       1-B
* @assignment   2. Odev
* @date         06.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include <iostream>
#include "Cumle.hpp"
#include "DosyadanOku.hpp"

int main(int argc, char* argv[]) {
    const char* dosyaYolu = (argc > 1) ? argv[1] : 0;

    Cumle cumle;
    DosyadanOku okuyucu;

    if (!okuyucu.dosyadanCumleOlustur(dosyaYolu, cumle)) {
        std::cerr << "Hata: Data.txt dosyasi bulunamadi veya acilamadi." << std::endl;
        return 1;
    }

    cumle.yazdir();
    return 0;
}
