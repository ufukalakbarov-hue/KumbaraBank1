#pragma once

#include "hesap.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace banka {

class Musteri {
public:
    Musteri(std::string musteriNo, std::string adSoyad);

    const std::string& musteriNo() const { return musteriNo_; }
    const std::string& adSoyad() const { return adSoyad_; }

    bool hesapBagla(std::shared_ptr<Hesap> hesap);
    bool hesabiVarMi(const std::string& hesapNo) const;

    std::size_t hesapSayisi() const { return hesaplar_.size(); }
    Hesap& hesap(std::size_t indis);
    const Hesap& hesap(std::size_t indis) const;
    const std::vector<std::shared_ptr<Hesap>>& hesaplar() const { return hesaplar_; }

private:
    std::string musteriNo_;
    std::string adSoyad_;
    std::vector<std::shared_ptr<Hesap>> hesaplar_;
};

} // namespace banka
