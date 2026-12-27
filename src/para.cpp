#include "para.hpp"

#include <cctype>
#include <cmath>
#include <sstream>

namespace banka {

Para Para::liradan(long long lira, int kurus) {
    if (lira < 0 && kurus > 0) {
        return Para(lira * 100LL - kurus);
    }
    return Para(lira * 100LL + kurus);
}

bool Para::metindenOku(const std::string& metin, Para& sonuc) {
    std::size_t bas = 0;
    while (bas < metin.size() && std::isspace(static_cast<unsigned char>(metin[bas]))) {
        ++bas;
    }
    std::size_t bit = metin.size();
    while (bit > bas && std::isspace(static_cast<unsigned char>(metin[bit - 1]))) {
        --bit;
    }
    if (bas == bit) {
        return false;
    }

    bool negatif = false;
    if (metin[bas] == '-' || metin[bas] == '+') {
        negatif = (metin[bas] == '-');
        ++bas;
    }
    if (bas == bit) {
        return false;
    }

    bool ayracGoruldu = false;
    bool liraRakamiVar = false;
    long long lira = 0;
    int kurus = 0;
    int kurusBasamak = 0;

    for (std::size_t i = bas; i < bit; ++i) {
        const char ch = metin[i];
        if (ch == ',' || ch == '.') {
            if (ayracGoruldu) {
                return false;
            }
            ayracGoruldu = true;
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        const int rakam = ch - '0';
        if (!ayracGoruldu) {
            liraRakamiVar = true;
            lira = lira * 10 + rakam;
        } else {
            if (kurusBasamak >= 2) {
                return false;
            }
            kurus = kurus * 10 + rakam;
            ++kurusBasamak;
        }
    }

    if (!liraRakamiVar && kurusBasamak == 0) {
        return false;
    }
    if (kurusBasamak == 1) {
        kurus *= 10;
    }

    const long long toplam = lira * 100LL + kurus;
    sonuc = Para(negatif ? -toplam : toplam);
    return true;
}

Para Para::yuzde(double oran) const {
    return Para(std::llround(static_cast<double>(kurus_) * oran / 100.0));
}

std::string Para::yaziya() const {
    std::ostringstream oss;
    oss << *this;
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Para& p) {
    unsigned long long mutlak = 0;
    if (p.kurus_ < 0) {
        os << '-';
        mutlak = 0ULL - static_cast<unsigned long long>(p.kurus_);
    } else {
        mutlak = static_cast<unsigned long long>(p.kurus_);
    }
    const unsigned long long lira = mutlak / 100ULL;
    const unsigned long long kurus = mutlak % 100ULL;
    os << lira << ',' << (kurus < 10ULL ? "0" : "") << kurus << " TL";
    return os;
}

Para operator*(int adet, const Para& p) {
    return p * adet;
}

} // namespace banka
