#include "islem.hpp"

#include <iomanip>

namespace banka {

std::string islemTuruAdi(IslemTuru tur) {
    switch (tur) {
        case IslemTuru::Yatirma:
            return "YATIRMA";
        case IslemTuru::Cekme:
            return "CEKME";
        case IslemTuru::Ucret:
            return "UCRET";
        case IslemTuru::Faiz:
            return "FAIZ";
        case IslemTuru::GecikmeFaizi:
            return "GECIKME_FAIZI";
    }
    return "BILINMIYOR";
}

std::ostream& operator<<(std::ostream& os, const Islem& islem) {
    os << islem.tarih << "  "
       << std::left << std::setw(14) << std::setfill(' ') << islemTuruAdi(islem.tur)
       << std::right << std::setw(12) << islem.tutar.yaziya()
       << "  bakiye " << islem.sonrakiBakiye;
    return os;
}

} // namespace banka
