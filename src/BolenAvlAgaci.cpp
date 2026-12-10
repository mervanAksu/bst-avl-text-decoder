/**
* @file         BolenAvlAgaci.cpp
* @description  Yinelemeli (iterative) AVL agaci ekleme, dengeleme, yaprak sayma ve bellek temizleme islemleri.
* @course       1-B
* @assignment   2. Odev
* @date         01.12.2026
* @author       Mervan Aksu - mervan.aksu@ogr.sakarya.edu.tr
*/

#include "BolenAvlAgaci.hpp"

BolenAvlAgaci::BolenAvlAgaci() : kok(0) {
}

BolenAvlAgaci::~BolenAvlAgaci() {
    temizle();
}

int BolenAvlAgaci::dalYuksekligi(const BolenDugum* dugum) const {
    if (dugum == 0) {
        return 0;
    }
    return dugum->yukseklikAl();
}

int BolenAvlAgaci::dengeDegeri(const BolenDugum* dugum) const {
    if (dugum == 0) {
        return 0;
    }
    return dalYuksekligi(dugum->solAl()) - dalYuksekligi(dugum->sagAl());
}

void BolenAvlAgaci::yuksekligiYenile(BolenDugum* dugum) {
    int solYukseklik = dalYuksekligi(dugum->solAl());
    int sagYukseklik = dalYuksekligi(dugum->sagAl());
    int buyuk = (solYukseklik > sagYukseklik) ? solYukseklik : sagYukseklik;
    dugum->yukseklikAyarla(buyuk + 1);
}

BolenDugum* BolenAvlAgaci::sagaDondur(BolenDugum* eksen) {
    BolenDugum* yeniKok = eksen->solAl();
    BolenDugum* aktarilanDal = yeniKok->sagAl();

    yeniKok->sagAyarla(eksen);
    eksen->solAyarla(aktarilanDal);

    yuksekligiYenile(eksen);
    yuksekligiYenile(yeniKok);
    return yeniKok;
}

BolenDugum* BolenAvlAgaci::solaDondur(BolenDugum* eksen) {
    BolenDugum* yeniKok = eksen->sagAl();
    BolenDugum* aktarilanDal = yeniKok->solAl();

    yeniKok->solAyarla(eksen);
    eksen->sagAyarla(aktarilanDal);

    yuksekligiYenile(eksen);
    yuksekligiYenile(yeniKok);
    return yeniKok;
}

BolenDugum* BolenAvlAgaci::altAgaciDengele(BolenDugum* eksen) {
    int fark = dengeDegeri(eksen);

    if (fark > 1) {
        if (dengeDegeri(eksen->solAl()) < 0) {
            eksen->solAyarla(solaDondur(eksen->solAl()));
        }
        return sagaDondur(eksen);
    }

    if (fark < -1) {
        if (dengeDegeri(eksen->sagAl()) > 0) {
            eksen->sagAyarla(sagaDondur(eksen->sagAl()));
        }
        return solaDondur(eksen);
    }

    return eksen;
}

void BolenAvlAgaci::bolenEkle(int bolen) {
    if (kok == 0) {
        kok = new BolenDugum(bolen);
        return;
    }

    BolenDugum* izYolu[64];
    bool solaGidildi[64];
    int derinlik = 0;
    BolenDugum* gecici = kok;

    while (gecici != 0) {
        int mevcutDeger = gecici->degerAl();
        if (bolen == mevcutDeger) {
            return;
        }
        izYolu[derinlik] = gecici;
        if (bolen < mevcutDeger) {
            solaGidildi[derinlik] = true;
            gecici = gecici->solAl();
        } else {
            solaGidildi[derinlik] = false;
            gecici = gecici->sagAl();
        }
        ++derinlik;
    }

    BolenDugum* yeniDugum = new BolenDugum(bolen);
    if (solaGidildi[derinlik - 1]) {
        izYolu[derinlik - 1]->solAyarla(yeniDugum);
    } else {
        izYolu[derinlik - 1]->sagAyarla(yeniDugum);
    }

    for (int i = derinlik - 1; i >= 0; --i) {
        BolenDugum* simdiki = izYolu[i];
        yuksekligiYenile(simdiki);
        BolenDugum* dengelenmis = altAgaciDengele(simdiki);

        if (dengelenmis != simdiki) {
            if (i == 0) {
                kok = dengelenmis;
            } else if (solaGidildi[i - 1]) {
                izYolu[i - 1]->solAyarla(dengelenmis);
            } else {
                izYolu[i - 1]->sagAyarla(dengelenmis);
            }
        }
    }
}

void BolenAvlAgaci::sayininBolenleriyleDoldur(int anaSayi) {
    if (anaSayi <= 3) {
        return;
    }

    // 32-bit tam sayilar icin kucuk bolen sayisi en fazla 800 olabilir.
    int kucukBolenler[1024];
    int kucukAdet = 0;

    // carpan 2'den karekoke kadar artarken anaSayi / carpan degerleri
    // dogal olarak buyukten kucuge dogru uretilir.
    for (int carpan = 2; carpan <= anaSayi / carpan; ++carpan) {
        if (anaSayi % carpan == 0) {
            int eslenik = anaSayi / carpan;
            bolenEkle(eslenik);
            if (eslenik != carpan && kucukAdet < 1024) {
                kucukBolenler[kucukAdet] = carpan;
                ++kucukAdet;
            }
        }
    }

    // Kucuk bolenler ters sirada eklendiginde tum bolenler kesinlikle
    // buyukten kucuge dogru AVL agacina yerlestirilmis olur.
    for (int i = kucukAdet - 1; i >= 0; --i) {
        bolenEkle(kucukBolenler[i]);
    }
}

int BolenAvlAgaci::yaprakSayisiniHesapla() const {
    if (kok == 0) {
        return 0;
    }

    const BolenDugum* yigin[64];
    int ust = 0;
    int yaprakAdedi = 0;

    yigin[ust++] = kok;

    while (ust > 0) {
        const BolenDugum* mevcut = yigin[--ust];
        if (mevcut->yaprakMi()) {
            ++yaprakAdedi;
        } else {
            if (mevcut->sagAl() != 0) {
                yigin[ust++] = mevcut->sagAl();
            }
            if (mevcut->solAl() != 0) {
                yigin[ust++] = mevcut->solAl();
            }
        }
    }

    return yaprakAdedi;
}

void BolenAvlAgaci::temizle() {
    BolenDugum* mevcut = kok;
    while (mevcut != 0) {
        if (mevcut->solAl() != 0) {
            BolenDugum* solCocuk = mevcut->solAl();
            mevcut->solAyarla(solCocuk->sagAl());
            solCocuk->sagAyarla(mevcut);
            mevcut = solCocuk;
        } else {
            BolenDugum* sonraki = mevcut->sagAl();
            delete mevcut;
            mevcut = sonraki;
        }
    }
    kok = 0;
}
