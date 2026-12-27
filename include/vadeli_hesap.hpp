#pragma once

#include "hesap.hpp"

namespace banka {

class VadeliHesap : public Hesap {
public:
    VadeliHesap(std::string no, Para baslangicBakiye, Tarih vadeTarihi, double yillikFaizOrani);

    const Tarih& vadeTarihi() const { return vadeTarihi_; }
    double yillikFaizOrani() const { return yillikFaizOrani_; }

    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;
    std::string turAdi() const override { return "Vadeli"; }

protected:
    bool cekilebilirMi(Para tutar, const Tarih& tarih) const override;
    void cekimHatasiFirlat(Para tutar, const Tarih& tarih) const override;

private:
    Tarih vadeTarihi_;
    double yillikFaizOrani_; // Örnek: 24.0 -> yıllık %24
};

} // namespace banka
