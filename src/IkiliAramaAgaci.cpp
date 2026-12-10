/**
* @file         IkiliAramaAgaci.cpp
* @description  Ikili arama agacina yinelemeli ekleme, yukseklik, azami AVL yaprak sayisi ve temizleme islemleri.
* @course       1-B
* @assignment   2. Odev
* @date         03.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "IkiliAramaAgaci.hpp"
#include "DugumYigini.hpp"

IkiliAramaAgaci::IkiliAramaAgaci() : kok(0) {
}

IkiliAramaAgaci::~IkiliAramaAgaci() {
    temizle();
}

void IkiliAramaAgaci::ekle(int deger) {
    if (kok == 0) {
        kok = new AgacDugum(deger, 0);
        return;
    }

    AgacDugum* gecici = kok;
    int derinlik = 0;

    while (true) {
        int mevcutSayi = gecici->sayiAl();
        if (deger < mevcutSayi) {
            if (gecici->solAl() == 0) {
                gecici->solAyarla(new AgacDugum(deger, derinlik + 1));
                return;
            }
            gecici = gecici->solAl();
            ++derinlik;
        } else if (deger > mevcutSayi) {
            if (gecici->sagAl() == 0) {
                gecici->sagAyarla(new AgacDugum(deger, derinlik + 1));
                return;
            }
            gecici = gecici->sagAl();
            ++derinlik;
        } else {
            return;
        }
    }
}

bool IkiliAramaAgaci::bosMu() const {
    return kok == 0;
}

int IkiliAramaAgaci::yukseklikBul() const {
    if (kok == 0) {
        return -1;
    }

    DugumYigini yigin;
    yigin.ekle(kok);

    int azamiDerinlik = 0;
    while (!yigin.bosMu()) {
        AgacDugum* mevcut = yigin.cikar();
        if (mevcut->derinlikAl() > azamiDerinlik) {
            azamiDerinlik = mevcut->derinlikAl();
        }
        if (mevcut->sagAl() != 0) {
            yigin.ekle(mevcut->sagAl());
        }
        if (mevcut->solAl() != 0) {
            yigin.ekle(mevcut->solAl());
        }
    }

    return azamiDerinlik;
}

int IkiliAramaAgaci::enYuksekAvlYaprakSayisi() const {
    if (kok == 0) {
        return 0;
    }

    DugumYigini yigin;
    yigin.ekle(kok);

    int azamiYaprak = 0;
    while (!yigin.bosMu()) {
        AgacDugum* mevcut = yigin.cikar();
        int dugumYaprak = mevcut->avlYaprakSayisiAl();
        if (dugumYaprak > azamiYaprak) {
            azamiYaprak = dugumYaprak;
        }
        if (mevcut->sagAl() != 0) {
            yigin.ekle(mevcut->sagAl());
        }
        if (mevcut->solAl() != 0) {
            yigin.ekle(mevcut->solAl());
        }
    }

    return azamiYaprak;
}

int IkiliAramaAgaci::satirTemsilDegeriHesapla() const {
    if (kok == 0) {
        return 0;
    }

    DugumYigini yigin;
    yigin.ekle(kok);

    int azamiDerinlik = 0;
    int azamiYaprak = 0;

    while (!yigin.bosMu()) {
        AgacDugum* mevcut = yigin.cikar();

        if (mevcut->derinlikAl() > azamiDerinlik) {
            azamiDerinlik = mevcut->derinlikAl();
        }

        int dugumYaprak = mevcut->avlYaprakSayisiAl();
        if (dugumYaprak > azamiYaprak) {
            azamiYaprak = dugumYaprak;
        }

        if (mevcut->sagAl() != 0) {
            yigin.ekle(mevcut->sagAl());
        }
        if (mevcut->solAl() != 0) {
            yigin.ekle(mevcut->solAl());
        }
    }

    return azamiDerinlik + azamiYaprak;
}

void IkiliAramaAgaci::temizle() {
    AgacDugum* mevcut = kok;
    while (mevcut != 0) {
        if (mevcut->solAl() != 0) {
            AgacDugum* solCocuk = mevcut->solAl();
            mevcut->solAyarla(solCocuk->sagAl());
            solCocuk->sagAyarla(mevcut);
            mevcut = solCocuk;
        } else {
            AgacDugum* sonraki = mevcut->sagAl();
            delete mevcut;
            mevcut = sonraki;
        }
    }
    kok = 0;
}
