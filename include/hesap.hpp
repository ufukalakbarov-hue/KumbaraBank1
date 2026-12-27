#pragma once

#include "islem.hpp"
#include "para.hpp"
#include "sinirli_gunluk.hpp"
#include "tarih.hpp"

#include <cstddef>
#include <ostream>
#include <string>

namespace banka {

class Hesap {
public:
    static constexpr std::size_t varsayilanGunlukKapasitesi = 20;

    Hesap(std::string no, Para baslangicBakiye,
          std::size_t gunlukKapasitesi = varsayilanGunlukKapasitesi);

    Hesap(const Hesap&) = delete;
    Hesap& operator=(const Hesap&) = delete;
    virtual ~Hesap() = default;

    const std::string& no() const { return no_; }
    Para bakiye() const { return bakiye_; }
    const SinirliGunluk<Islem>& gunluk() const { return gunluk_; }

    // Sanal olmayan ortak çekim akışı (Template Method deseni)
    bool paraCek(Para tutar, const Tarih& tarih);

    // E2: Hata fırlatan sürüm; çekim yapılamazsa bakiye ve günlük değişmez
    void paraCekGuvenli(Para tutar, const Tarih& tarih);

    bool paraYatir(Para tutar, const Tarih& tarih);

    virtual void aySonu(const Tarih& bugun) = 0;
    virtual std::string ozet() const = 0;
    virtual std::string turAdi() const = 0;

protected:
    // Türler yalnızca kendi çekim kuralını bu kancayla belirler
    virtual bool cekilebilirMi(Para tutar, const Tarih& tarih) const;
    virtual void cekimHatasiFirlat(Para tutar, const Tarih& tarih) const;

    void islemKaydet(IslemTuru tur, Para tutar, const Tarih& tarih);

    std::string no_;
    Para bakiye_;
    SinirliGunluk<Islem> gunluk_;
};

std::ostream& operator<<(std::ostream& os, const Hesap& hesap);

} // namespace banka
