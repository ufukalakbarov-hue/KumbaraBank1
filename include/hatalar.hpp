#pragma once

#include <stdexcept>
#include <string>
#include <utility>

namespace banka {

class BankaHatasi : public std::runtime_error {
public:
    explicit BankaHatasi(std::string ileti) : std::runtime_error(std::move(ileti)) {}
};

class YetersizBakiye : public BankaHatasi {
public:
    explicit YetersizBakiye(std::string ileti) : BankaHatasi(std::move(ileti)) {}
};

class HesapBulunamadi : public BankaHatasi {
public:
    explicit HesapBulunamadi(std::string hesapNo)
        : BankaHatasi("Hesap bulunamadı: " + hesapNo), hesapNo_(std::move(hesapNo)) {}

    const std::string& hesapNo() const { return hesapNo_; }

private:
    std::string hesapNo_;
};

class VadeDolmadi : public BankaHatasi {
public:
    explicit VadeDolmadi(std::string ileti) : BankaHatasi(std::move(ileti)) {}
};

class GecersizIslem : public BankaHatasi {
public:
    explicit GecersizIslem(std::string ileti) : BankaHatasi(std::move(ileti)) {}
};

} // namespace banka
