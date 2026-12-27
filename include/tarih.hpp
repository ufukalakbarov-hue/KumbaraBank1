#pragma once

#include <compare>
#include <istream>
#include <ostream>
#include <string>

namespace banka {

struct Tarih {
    int yil = 2026;
    int ay = 1;
    int gun = 1;

    auto operator<=>(const Tarih&) const = default;
    bool operator==(const Tarih&) const = default;

    bool gecerliMi() const;
    Tarih birAySonra() const;
    std::string yaziya() const;

    static bool artikYilMi(int yil);
    static int ayinGunSayisi(int yil, int ay);
};

std::ostream& operator<<(std::ostream& os, const Tarih& t);
std::istream& operator>>(std::istream& is, Tarih& t);

} // namespace banka
