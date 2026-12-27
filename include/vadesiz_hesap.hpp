#pragma once

#include "hesap.hpp"

namespace banka {

class VadesizHesap : public Hesap {
public:
    static constexpr long long varsayilanAylikUcretKurus = 500; // 5,00 TL

    VadesizHesap(std::string no, Para baslangicBakiye, Para ekHesapLimiti,
                 Para aylikUcret = Para(varsayilanAylikUcretKurus));

    Para ekHesapLimiti() const { return ekHesapLimiti_; }
    Para aylikUcret() const { return aylikUcret_; }

    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;
    std::string turAdi() const override { return "Vadesiz"; }

protected:
    bool cekilebilirMi(Para tutar, const Tarih& tarih) const override;
    void cekimHatasiFirlat(Para tutar, const Tarih& tarih) const override;

private:
    Para ekHesapLimiti_;
    Para aylikUcret_;
};

} // namespace banka
