#pragma once

#include <compare>
#include <ostream>
#include <string>

namespace banka {

class Para {
public:
    explicit Para(long long kurus = 0) : kurus_(kurus) {}

    static Para liradan(long long lira, int kurus = 0);
    static bool metindenOku(const std::string& metin, Para& sonuc);

    long long kurus() const { return kurus_; }
    Para yuzde(double oran) const;

    Para operator+(const Para& sag) const { return Para(kurus_ + sag.kurus_); }
    Para operator-(const Para& sag) const { return Para(kurus_ - sag.kurus_); }
    Para operator-() const { return Para(-kurus_); }
    Para operator*(int adet) const { return Para(kurus_ * adet); }

    Para& operator+=(const Para& sag) {
        kurus_ += sag.kurus_;
        return *this;
    }

    Para& operator-=(const Para& sag) {
        kurus_ -= sag.kurus_;
        return *this;
    }

    bool operator==(const Para&) const = default;
    auto operator<=>(const Para&) const = default;

    std::string yaziya() const;

    friend std::ostream& operator<<(std::ostream& os, const Para& p);

private:
    long long kurus_;
};

Para operator*(int adet, const Para& p);

} // namespace banka
