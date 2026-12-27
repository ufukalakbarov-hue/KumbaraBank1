#pragma once

#include "para.hpp"
#include "tarih.hpp"

#include <ostream>
#include <string>

namespace banka {

enum class IslemTuru {
    Yatirma,
    Cekme,
    Ucret,
    Faiz,
    GecikmeFaizi
};

std::string islemTuruAdi(IslemTuru tur);

struct Islem {
    IslemTuru tur = IslemTuru::Yatirma;
    Para tutar;
    Para sonrakiBakiye;
    Tarih tarih;
};

std::ostream& operator<<(std::ostream& os, const Islem& islem);

} // namespace banka
