#include "vadeli_hesap.hpp"

#include "hatalar.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace banka {

VadeliHesap::VadeliHesap(std::string no, Para baslangicBakiye, Tarih vadeTarihi,
                         double yillikFaizOrani)
    : Hesap(std::move(no), baslangicBakiye),
      vadeTarihi_(vadeTarihi),
      yillikFaizOrani_(yillikFaizOrani < 0.0 ? 0.0 : yillikFaizOrani) {}

void VadeliHesap::aySonu(const Tarih& bugun) {
    if (bakiye_ > Para(0) && yillikFaizOrani_ > 0.0) {
        const Para faiz = bakiye_.yuzde(yillikFaizOrani_ / 12.0);
        if (faiz > Para(0)) {
            bakiye_ += faiz;
            islemKaydet(IslemTuru::Faiz, faiz, bugun);
        }
    }
}

std::string VadeliHesap::ozet() const {
    std::ostringstream oss;
    oss << "[Vadeli] " << no_ << "  bakiye " << bakiye_
        << "  (vade " << vadeTarihi_ << ", yıllık %"
        << std::fixed << std::setprecision(2) << yillikFaizOrani_ << ")";
    return oss.str();
}

bool VadeliHesap::cekilebilirMi(Para tutar, const Tarih& tarih) const {
    return tarih >= vadeTarihi_ && tutar <= bakiye_;
}

void VadeliHesap::cekimHatasiFirlat(Para tutar, const Tarih& tarih) const {
    if (tarih < vadeTarihi_) {
        throw VadeDolmadi("[Vadeli] " + no_ + ": vade dolmadan çekim yapılamaz (vade " +
                          vadeTarihi_.yaziya() + ").");
    }
    throw YetersizBakiye("[Vadeli] " + no_ + ": yetersiz bakiye (istenen " + tutar.yaziya() +
                         ", mevcut " + bakiye_.yaziya() + ").");
}

} // namespace banka
