#include "hesap.hpp"

#include "hatalar.hpp"

#include <utility>

namespace banka {

Hesap::Hesap(std::string no, Para baslangicBakiye, std::size_t gunlukKapasitesi)
    : no_(std::move(no)), bakiye_(baslangicBakiye), gunluk_(gunlukKapasitesi) {}

bool Hesap::paraCek(Para tutar, const Tarih& tarih) {
    if (tutar <= Para(0) || !cekilebilirMi(tutar, tarih)) {
        return false;
    }
    bakiye_ -= tutar;
    islemKaydet(IslemTuru::Cekme, tutar, tarih);
    return true;
}

void Hesap::paraCekGuvenli(Para tutar, const Tarih& tarih) {
    if (tutar <= Para(0)) {
        throw GecersizIslem("Çekilecek tutar sıfırdan büyük olmalıdır.");
    }
    if (!cekilebilirMi(tutar, tarih)) {
        cekimHatasiFirlat(tutar, tarih);
    }
    bakiye_ -= tutar;
    islemKaydet(IslemTuru::Cekme, tutar, tarih);
}

bool Hesap::paraYatir(Para tutar, const Tarih& tarih) {
    if (tutar <= Para(0)) {
        return false;
    }
    bakiye_ += tutar;
    islemKaydet(IslemTuru::Yatirma, tutar, tarih);
    return true;
}

bool Hesap::cekilebilirMi(Para tutar, const Tarih&) const {
    return tutar <= bakiye_;
}

void Hesap::cekimHatasiFirlat(Para tutar, const Tarih&) const {
    throw YetersizBakiye("[" + turAdi() + "] " + no_ + ": yetersiz bakiye (istenen " +
                         tutar.yaziya() + ", mevcut " + bakiye_.yaziya() + ").");
}

void Hesap::islemKaydet(IslemTuru tur, Para tutar, const Tarih& tarih) {
    gunluk_.ekle(Islem{tur, tutar, bakiye_, tarih});
}

std::ostream& operator<<(std::ostream& os, const Hesap& hesap) {
    return os << hesap.ozet();
}

} // namespace banka
