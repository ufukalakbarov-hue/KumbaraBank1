#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <utility>

namespace banka {

template <typename T>
class Kuyruk {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;

        explicit Dugum(const T& d) : deger(d), sonraki(nullptr) {}
        explicit Dugum(T&& d) : deger(std::move(d)), sonraki(nullptr) {}
    };

public:
    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const Dugum* dugum = nullptr) : dugum_(dugum) {}

        reference operator*() const { return dugum_->deger; }
        pointer operator->() const { return &(dugum_->deger); }

        const_iterator& operator++() {
            if (dugum_ != nullptr) {
                dugum_ = dugum_->sonraki.get();
            }
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator eski = *this;
            ++(*this);
            return eski;
        }

        bool operator==(const const_iterator& diger) const { return dugum_ == diger.dugum_; }
        bool operator!=(const const_iterator& diger) const { return dugum_ != diger.dugum_; }

    private:
        const Dugum* dugum_; // gözlemci işaretçi, sahiplik almaz
    };

    Kuyruk() = default;

    Kuyruk(const Kuyruk& diger) {
        for (const T& eleman : diger) {
            ekle(eleman);
        }
    }

    Kuyruk& operator=(const Kuyruk& diger) {
        if (this != &diger) {
            Kuyruk kopya(diger);
            std::swap(bas_, kopya.bas_);
            std::swap(son_, kopya.son_);
            std::swap(boyut_, kopya.boyut_);
        }
        return *this;
    }

    Kuyruk(Kuyruk&& diger) noexcept
        : bas_(std::move(diger.bas_)), son_(diger.son_), boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Kuyruk& operator=(Kuyruk&& diger) noexcept {
        if (this != &diger) {
            temizle();
            bas_ = std::move(diger.bas_);
            son_ = diger.son_;
            boyut_ = diger.boyut_;
            diger.son_ = nullptr;
            diger.boyut_ = 0;
        }
        return *this;
    }

    ~Kuyruk() { temizle(); }

    void ekle(const T& deger) {
        auto yeni = std::make_unique<Dugum>(deger);
        dugumEkle(std::move(yeni));
    }

    void ekle(T&& deger) {
        auto yeni = std::make_unique<Dugum>(std::move(deger));
        dugumEkle(std::move(yeni));
    }

    void cikar() {
        if (bosMu()) {
            throw std::out_of_range("Boş kuyruktan eleman çıkarılamaz.");
        }
        bas_ = std::move(bas_->sonraki);
        --boyut_;
        if (bas_ == nullptr) {
            son_ = nullptr;
        }
    }

    const T& on() const {
        if (bosMu()) {
            throw std::out_of_range("Boş kuyruğun ön elemanı yok.");
        }
        return bas_->deger;
    }

    bool bosMu() const noexcept { return boyut_ == 0; }
    std::size_t boyut() const noexcept { return boyut_; }

    void temizle() noexcept {
        // Büyük kuyruklarda özyinelemeli yıkım yığın taşması yapmasın diye döngüyle serbest bırakılır.
        while (bas_ != nullptr) {
            bas_ = std::move(bas_->sonraki);
        }
        son_ = nullptr;
        boyut_ = 0;
    }

    const_iterator begin() const noexcept { return const_iterator(bas_.get()); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }
    const_iterator cbegin() const noexcept { return begin(); }
    const_iterator cend() const noexcept { return end(); }

private:
    void dugumEkle(std::unique_ptr<Dugum> yeni) {
        Dugum* ham = yeni.get(); // std::move öncesinde gözlemci işaretçi alınır
        if (son_ == nullptr) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr; // gözlemci: sona O(1) ekleme için
    std::size_t boyut_ = 0;
};

} // namespace banka
