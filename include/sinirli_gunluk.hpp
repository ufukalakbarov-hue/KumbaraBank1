#pragma once

#include "kuyruk.hpp"

#include <cstddef>
#include <utility>

namespace banka {

template <typename T>
class SinirliGunluk {
public:
    using const_iterator = typename Kuyruk<T>::const_iterator;

    explicit SinirliGunluk(std::size_t kapasite = 20) : kapasite_(kapasite) {}

    void ekle(const T& kayit) {
        if (kapasite_ == 0) {
            return;
        }
        kuyruk_.ekle(kayit);
        if (kuyruk_.boyut() > kapasite_) {
            kuyruk_.cikar();
        }
    }

    void ekle(T&& kayit) {
        if (kapasite_ == 0) {
            return;
        }
        kuyruk_.ekle(std::move(kayit));
        if (kuyruk_.boyut() > kapasite_) {
            kuyruk_.cikar();
        }
    }

    std::size_t boyut() const noexcept { return kuyruk_.boyut(); }
    std::size_t kapasite() const noexcept { return kapasite_; }
    bool bosMu() const noexcept { return kuyruk_.bosMu(); }

    const_iterator begin() const noexcept { return kuyruk_.begin(); }
    const_iterator end() const noexcept { return kuyruk_.end(); }
    const_iterator cbegin() const noexcept { return kuyruk_.cbegin(); }
    const_iterator cend() const noexcept { return kuyruk_.cend(); }

private:
    Kuyruk<T> kuyruk_; // kalıtım yerine kompozisyon (has-a)
    std::size_t kapasite_;
};

} // namespace banka
