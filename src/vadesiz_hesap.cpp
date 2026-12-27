#include "vadesiz_hesap.hpp"

#include "hatalar.hpp"

#include <sstream>
#include <utility>

namespace banka {

VadesizHesap::VadesizHesap(std::string no, Para baslangicBakiye, Para ekHesapLimiti,
                           Para aylikUcret)
    : Hesap(std::move(no), baslangicBakiye),
      ekHesapLimiti_(ekHesapLimiti < Para(0) ? Para(0) : ekHesapLimiti),
      aylikUcret_(aylikUcret < Para(0) ? Para(0) : aylikUcret) {}

void VadesizHesap::aySonu(const Tarih& bugun) {
    if (aylikUcret_ > Para(0)) {
        bakiye_ -= aylikUcret_;
        islemKaydet(IslemTuru::Ucret, aylikUcret_, bugun);
    }
}

std::string VadesizHesap::ozet() const {
    std::ostringstream oss;
    oss << "[Vadesiz] " << no_ << "  bakiye " << bakiye_
        << "  (ek hesap limiti " << ekHesapLimiti_ << ")";
    return oss.str();
}

bool VadesizHesap::cekilebilirMi(Para tutar, const Tarih&) const {
    return tutar <= bakiye_ + ekHesapLimiti_;
}

void VadesizHesap::cekimHatasiFirlat(Para tutar, const Tarih&) const {
    const Para kullanilabilir = bakiye_ + ekHesapLimiti_;
    throw YetersizBakiye("[Vadesiz] " + no_ + ": yetersiz bakiye (istenen " + tutar.yaziya() +
                         ", kullanılabilir " + kullanilabilir.yaziya() + ").");
}

} // namespace banka
