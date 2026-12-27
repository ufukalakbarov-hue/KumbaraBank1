#pragma once

#include "hesap.hpp"

namespace banka {

class KrediKartiHesabi : public Hesap {
public:
    KrediKartiHesabi(std::string no, Para limit, double aylikGecikmeFaizOrani,
                     Para baslangicBorcu = Para(0));

    Para limit() const { return limit_; }
    double aylikGecikmeFaizOrani() const { return aylikGecikmeFaizOrani_; }
    Para borc() const;
    Para kullanilabilirLimit() const;

    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;
    std::string turAdi() const override { return "KrediKarti"; }

protected:
    bool cekilebilirMi(Para tutar, const Tarih& tarih) const override;
    void cekimHatasiFirlat(Para tutar, const Tarih& tarih) const override;

private:
    Para limit_;
    double aylikGecikmeFaizOrani_; // Örnek: 4.25 -> aylık %4,25
};

} // namespace banka
