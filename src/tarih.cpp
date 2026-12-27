#include "tarih.hpp"

#include <iomanip>
#include <sstream>

namespace banka {

bool Tarih::artikYilMi(int yil) {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

int Tarih::ayinGunSayisi(int yil, int ay) {
    switch (ay) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            return 31;
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        case 2:
            return artikYilMi(yil) ? 29 : 28;
        default:
            return 0;
    }
}

bool Tarih::gecerliMi() const {
    if (yil < 1 || ay < 1 || ay > 12) {
        return false;
    }
    const int maksGun = ayinGunSayisi(yil, ay);
    return gun >= 1 && gun <= maksGun;
}

Tarih Tarih::birAySonra() const {
    const int mevcutAySonu = ayinGunSayisi(yil, ay);
    const bool aySonundaydi = (gun == mevcutAySonu);

    int yeniYil = yil;
    int yeniAy = ay + 1;
    if (yeniAy > 12) {
        yeniAy = 1;
        ++yeniYil;
    }

    const int yeniAySonu = ayinGunSayisi(yeniYil, yeniAy);
    const int yeniGun = aySonundaydi ? yeniAySonu : (gun > yeniAySonu ? yeniAySonu : gun);
    return Tarih{yeniYil, yeniAy, yeniGun};
}

std::string Tarih::yaziya() const {
    std::ostringstream oss;
    oss << *this;
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Tarih& t) {
    os << std::setw(4) << std::setfill('0') << t.yil << '-'
       << std::setw(2) << std::setfill('0') << t.ay << '-'
       << std::setw(2) << std::setfill('0') << t.gun;
    return os;
}

std::istream& operator>>(std::istream& is, Tarih& t) {
    int yil = 0;
    int ay = 0;
    int gun = 0;
    if (is >> yil >> ay >> gun) {
        Tarih aday{yil, ay, gun};
        if (aday.gecerliMi()) {
            t = aday;
        } else {
            is.setstate(std::ios::failbit);
        }
    }
    return is;
}

} // namespace banka
