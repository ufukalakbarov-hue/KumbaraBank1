#include "kredi_karti_hesabi.hpp"

#include "hatalar.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace banka {

KrediKartiHesabi::KrediKartiHesabi(std::string no, Para limit, double aylikGecikmeFaizOrani,
                                   Para baslangicBorcu)
    : Hesap(std::move(no), baslangicBorcu > Para(0) ? -baslangicBorcu : Para(0)),
      limit_(limit < Para(0) ? Para(0) : limit),
      aylikGecikmeFaizOrani_(aylikGecikmeFaizOrani < 0.0 ? 0.0 : aylikGecikmeFaizOrani) {}

Para KrediKartiHesabi::borc() const {
    return bakiye_ < Para(0) ? -bakiye_ : Para(0);
}

Para KrediKartiHesabi::kullanilabilirLimit() const {
    return limit_ + bakiye_;
}

void KrediKartiHesabi::aySonu(const Tarih& bugun) {
    const Para odenmeyenBorc = borc();
    if (odenmeyenBorc > Para(0) && aylikGecikmeFaizOrani_ > 0.0) {
        const Para faiz = odenmeyenBorc.yuzde(aylikGecikmeFaizOrani_);
        if (faiz > Para(0)) {
            bakiye_ -= faiz;
            islemKaydet(IslemTuru::GecikmeFaizi, faiz, bugun);
        }
    }
}

std::string KrediKartiHesabi::ozet() const {
    std::ostringstream oss;
    oss << "[KrediKarti] " << no_ << "  bakiye " << bakiye_
        << "  (borç " << borc() << " / limit " << limit_
        << ", gecikme %" << std::fixed << std::setprecision(2) << aylikGecikmeFaizOrani_ << ")";
    return oss.str();
}

bool KrediKartiHesabi::cekilebilirMi(Para tutar, const Tarih&) const {
    return tutar <= kullanilabilirLimit();
}

void KrediKartiHesabi::cekimHatasiFirlat(Para tutar, const Tarih&) const {
    throw YetersizBakiye("[KrediKarti] " + no_ + ": limit yetersiz (istenen " + tutar.yaziya() +
                         ", kullanılabilir limit " + kullanilabilirLimit().yaziya() + ").");
}

} // namespace banka
