/**
* @file         DosyadanOku.cpp
* @description  Data.txt dosyasini yuksek hizda tamponlu okuyup satir bazli agac analizini yapan kaynak dosyasi.
* @course       1-B
* @assignment   2. Odev
* @date         05.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "DosyadanOku.hpp"
#include "Karakter.hpp"

DosyadanOku::DosyadanOku() : tampon(0), tamponBoyutu(65536) {
    tampon = new char[tamponBoyutu];
}

DosyadanOku::~DosyadanOku() {
    delete[] tampon;
    tampon = 0;
}

bool DosyadanOku::kaynakDosyayiAc(std::ifstream& giris, const char* ozelYol) const {
    if (ozelYol != 0 && ozelYol[0] != '\0') {
        giris.open(ozelYol, std::ios::in | std::ios::binary);
        return giris.is_open();
    }

    const char* olasiYollar[5] = {
        "Data.txt",
        "data.txt",
        "doc/Data.txt",
        "bin/Data.txt",
        "../Data.txt"
    };

    for (int i = 0; i < 5; ++i) {
        giris.clear();
        giris.open(olasiYollar[i], std::ios::in | std::ios::binary);
        if (giris.is_open()) {
            return true;
        }
    }

    return false;
}

void DosyadanOku::satiriTamamla(IkiliAramaAgaci& agac, Cumle& hedefCumle) const {
    if (agac.bosMu()) {
        return;
    }

    int temsilSayisi = agac.satirTemsilDegeriHesapla();
    Karakter* uretilenKarakter = new Karakter(temsilSayisi);
    hedefCumle.karakterIsle(uretilenKarakter);
}

bool DosyadanOku::dosyadanCumleOlustur(const char* dosyaYolu, Cumle& hedefCumle) {
    std::ifstream giris;
    if (!kaynakDosyayiAc(giris, dosyaYolu)) {
        return false;
    }

    IkiliAramaAgaci* satirAgaci = new IkiliAramaAgaci();
    int anlikSayi = 0;
    bool sayiOkunuyor = false;
    bool satirDolu = false;

    while (giris) {
        giris.read(tampon, tamponBoyutu);
        std::streamsize okunan = giris.gcount();
        if (okunan <= 0) {
            break;
        }

        for (std::streamsize i = 0; i < okunan; ++i) {
            char ch = tampon[i];
            if (ch >= '0' && ch <= '9') {
                anlikSayi = (anlikSayi * 10) + (ch - '0');
                sayiOkunuyor = true;
            } else if (ch == '\n') {
                if (sayiOkunuyor) {
                    satirAgaci->ekle(anlikSayi);
                    anlikSayi = 0;
                    sayiOkunuyor = false;
                    satirDolu = true;
                }
                if (satirDolu) {
                    satiriTamamla(*satirAgaci, hedefCumle);
                    satirAgaci->temizle();
                    satirDolu = false;
                }
            } else {
                if (sayiOkunuyor) {
                    satirAgaci->ekle(anlikSayi);
                    anlikSayi = 0;
                    sayiOkunuyor = false;
                    satirDolu = true;
                }
            }
        }
    }

    if (sayiOkunuyor) {
        satirAgaci->ekle(anlikSayi);
        satirDolu = true;
    }
    if (satirDolu) {
        satiriTamamla(*satirAgaci, hedefCumle);
        satirAgaci->temizle();
    }

    delete satirAgaci;
    giris.close();

    hedefCumle.sonlandir();
    return true;
}
