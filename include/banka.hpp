#pragma once

#include "hesap.hpp"
#include "islem.hpp"
#include "musteri.hpp"
#include "para.hpp"
#include "tarih.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace banka {

struct IslemKaydi {
    std::string hesapNo;
    Islem islem;
};

class Banka {
public:
    explicit Banka(Tarih baslangicTarihi = Tarih{2026, 11, 30});

    Banka(const Banka&) = delete;
    Banka& operator=(const Banka&) = delete;

    const Tarih& tarih() const { return bugun_; }
    void tarihAyarla(const Tarih& yeniTarih);

    bool musteriEkle(const std::string& musteriNo, const std::string& adSoyad);
    Musteri* musteriBul(const std::string& musteriNo);
    const Musteri* musteriBul(const std::string& musteriNo) const;
    const std::vector<Musteri>& musteriler() const { return musteriler_; }

    bool hesapEkle(std::shared_ptr<Hesap> hesap);
    Hesap* hesapBul(const std::string& hesapNo);             // E1: O(1) hash erişimi
    const Hesap* hesapBul(const std::string& hesapNo) const; // E1: O(1) hash erişimi
    const std::vector<std::shared_ptr<Hesap>>& hesaplar() const { return hesaplar_; }

    bool ortakEkle(const std::string& hesapNo, const std::string& musteriNo);
    std::vector<std::string> hesapSahipleri(const std::string& hesapNo) const;

    bool paraYatir(const std::string& hesapNo, Para tutar);
    bool paraCek(const std::string& hesapNo, Para tutar);
    bool havale(const std::string& kaynakNo, const std::string& hedefNo, Para tutar);

    // E2: İstisnalarla güçlü garanti sağlayan sürümler
    void paraYatirGuvenli(const std::string& hesapNo, Para tutar);
    void paraCekGuvenli(const std::string& hesapNo, Para tutar);
    void havaleGuvenli(const std::string& kaynakNo, const std::string& hedefNo, Para tutar);

    std::size_t aySonunuIslet();

    // E3: Öbek (priority_queue) ile tüm hesaplardaki en büyük N işlem
    std::vector<IslemKaydi> enBuyukIslemler(std::size_t adet = 10) const;

    // E5: Raporlar
    std::vector<const Hesap*> eksiBakiyeliHesaplar() const;
    Para toplamMevduat() const;
    std::vector<const Hesap*> bakiyeyeGoreSiraliHesaplar() const;

    bool ornekVeriEkle();

private:
    std::vector<std::shared_ptr<Hesap>> hesaplar_;
    std::unordered_map<std::string, Hesap*> hesapIndeksi_; // gözlemci işaretçiler (O(1) arama)
    std::vector<Musteri> musteriler_;
    Tarih bugun_;
    bool ornekYuklendi_ = false;
};

} // namespace banka
