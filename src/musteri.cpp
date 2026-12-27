#include "musteri.hpp"

#include <stdexcept>
#include <utility>

namespace banka {

Musteri::Musteri(std::string musteriNo, std::string adSoyad)
    : musteriNo_(std::move(musteriNo)), adSoyad_(std::move(adSoyad)) {}

bool Musteri::hesapBagla(std::shared_ptr<Hesap> hesap) {
    if (hesap == nullptr || hesabiVarMi(hesap->no())) {
        return false;
    }
    hesaplar_.push_back(std::move(hesap));
    return true;
}

bool Musteri::hesabiVarMi(const std::string& hesapNo) const {
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) {
            return true;
        }
    }
    return false;
}

Hesap& Musteri::hesap(std::size_t indis) {
    if (indis >= hesaplar_.size()) {
        throw std::out_of_range("Geçersiz hesap indisi.");
    }
    return *hesaplar_[indis];
}

const Hesap& Musteri::hesap(std::size_t indis) const {
    if (indis >= hesaplar_.size()) {
        throw std::out_of_range("Geçersiz hesap indisi.");
    }
    return *hesaplar_[indis];
}

} // namespace banka
