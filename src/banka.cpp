#include "banka.hpp"

#include "hatalar.hpp"
#include "kredi_karti_hesabi.hpp"
#include "vadeli_hesap.hpp"
#include "vadesiz_hesap.hpp"

#include <algorithm>
#include <queue>
#include <utility>

namespace banka {

Banka::Banka(Tarih baslangicTarihi) : bugun_(baslangicTarihi) {}

void Banka::tarihAyarla(const Tarih& yeniTarih) {
    if (yeniTarih.gecerliMi()) {
        bugun_ = yeniTarih;
    }
}

bool Banka::musteriEkle(const std::string& musteriNo, const std::string& adSoyad) {
    if (musteriNo.empty() || adSoyad.empty() || musteriBul(musteriNo) != nullptr) {
        return false;
    }
    musteriler_.emplace_back(musteriNo, adSoyad);
    return true;
}

Musteri* Banka::musteriBul(const std::string& musteriNo) {
    for (auto& m : musteriler_) {
        if (m.musteriNo() == musteriNo) {
            return &m;
        }
    }
    return nullptr;
}

const Musteri* Banka::musteriBul(const std::string& musteriNo) const {
    for (const auto& m : musteriler_) {
        if (m.musteriNo() == musteriNo) {
            return &m;
        }
    }
    return nullptr;
}

bool Banka::hesapEkle(std::shared_ptr<Hesap> hesap) {
    if (hesap == nullptr || hesap->no().empty()) {
        return false;
    }
    if (hesapIndeksi_.find(hesap->no()) != hesapIndeksi_.end()) {
        return false;
    }
    Hesap* gozlemci = hesap.get();
    hesapIndeksi_.emplace(hesap->no(), gozlemci);
    hesaplar_.push_back(std::move(hesap));
    return true;
}

Hesap* Banka::hesapBul(const std::string& hesapNo) {
    const auto it = hesapIndeksi_.find(hesapNo);
    return it == hesapIndeksi_.end() ? nullptr : it->second;
}

const Hesap* Banka::hesapBul(const std::string& hesapNo) const {
    const auto it = hesapIndeksi_.find(hesapNo);
    return it == hesapIndeksi_.end() ? nullptr : it->second;
}

bool Banka::ortakEkle(const std::string& hesapNo, const std::string& musteriNo) {
    const auto hIt = hesapIndeksi_.find(hesapNo);
    Musteri* musteri = musteriBul(musteriNo);
    if (hIt == hesapIndeksi_.end() || musteri == nullptr) {
        return false;
    }
    for (const auto& h : hesaplar_) {
        if (h.get() == hIt->second) {
            return musteri->hesapBagla(h);
        }
    }
    return false;
}

std::vector<std::string> Banka::hesapSahipleri(const std::string& hesapNo) const {
    std::vector<std::string> sahipler;
    for (const auto& m : musteriler_) {
        if (m.hesabiVarMi(hesapNo)) {
            sahipler.push_back(m.adSoyad());
        }
    }
    return sahipler;
}

bool Banka::paraYatir(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    return h != nullptr && h->paraYatir(tutar, bugun_);
}

bool Banka::paraCek(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    return h != nullptr && h->paraCek(tutar, bugun_);
}

bool Banka::havale(const std::string& kaynakNo, const std::string& hedefNo, Para tutar) {
    Hesap* kaynak = hesapBul(kaynakNo);
    Hesap* hedef = hesapBul(hedefNo);
    if (kaynak == nullptr || hedef == nullptr || kaynak == hedef) {
        return false;
    }
    // Önce çekim yapılır; başarısızsa iki hesap da değişmemiş olur.
    if (!kaynak->paraCek(tutar, bugun_)) {
        return false;
    }
    hedef->paraYatir(tutar, bugun_);
    return true;
}

void Banka::paraYatirGuvenli(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    if (h == nullptr) {
        throw HesapBulunamadi(hesapNo);
    }
    if (!h->paraYatir(tutar, bugun_)) {
        throw GecersizIslem("Yatırılacak tutar sıfırdan büyük olmalıdır.");
    }
}

void Banka::paraCekGuvenli(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    if (h == nullptr) {
        throw HesapBulunamadi(hesapNo);
    }
    h->paraCekGuvenli(tutar, bugun_);
}

void Banka::havaleGuvenli(const std::string& kaynakNo, const std::string& hedefNo, Para tutar) {
    if (tutar <= Para(0)) {
        throw GecersizIslem("Havale tutarı sıfırdan büyük olmalıdır.");
    }
    Hesap* kaynak = hesapBul(kaynakNo);
    if (kaynak == nullptr) {
        throw HesapBulunamadi(kaynakNo);
    }
    Hesap* hedef = hesapBul(hedefNo);
    if (hedef == nullptr) {
        throw HesapBulunamadi(hedefNo);
    }
    if (kaynak == hedef) {
        throw GecersizIslem("Aynı hesaba havale yapılamaz.");
    }
    // Çekim önce doğrulanıp uygulanır; istisna fırlarsa iki bakiye de değişmez.
    kaynak->paraCekGuvenli(tutar, bugun_);
    hedef->paraYatir(tutar, bugun_);
}

std::size_t Banka::aySonunuIslet() {
    bugun_ = bugun_.birAySonra();
    for (const auto& h : hesaplar_) {
        h->aySonu(bugun_);
    }
    return hesaplar_.size();
}

std::vector<IslemKaydi> Banka::enBuyukIslemler(std::size_t adet) const {
    if (adet == 0) {
        return {};
    }

    auto karsilastir = [](const IslemKaydi& sol, const IslemKaydi& sag) {
        if (sol.islem.tutar != sag.islem.tutar) {
            return sol.islem.tutar < sag.islem.tutar;
        }
        return sol.islem.tarih < sag.islem.tarih;
    };

    std::priority_queue<IslemKaydi, std::vector<IslemKaydi>, decltype(karsilastir)> obek(
        karsilastir);

    for (const auto& h : hesaplar_) {
        for (const auto& islem : h->gunluk()) {
            obek.push(IslemKaydi{h->no(), islem});
        }
    }

    std::vector<IslemKaydi> sonuc;
    while (!obek.empty() && sonuc.size() < adet) {
        sonuc.push_back(obek.top());
        obek.pop();
    }
    return sonuc;
}

std::vector<const Hesap*> Banka::eksiBakiyeliHesaplar() const {
    std::vector<const Hesap*> sonuc;
    for (const auto& h : hesaplar_) {
        if (h->bakiye() < Para(0)) {
            sonuc.push_back(h.get());
        }
    }
    return sonuc;
}

Para Banka::toplamMevduat() const {
    Para toplam(0);
    for (const auto& h : hesaplar_) {
        if (h->bakiye() > Para(0)) {
            toplam += h->bakiye();
        }
    }
    return toplam;
}

std::vector<const Hesap*> Banka::bakiyeyeGoreSiraliHesaplar() const {
    std::vector<const Hesap*> sonuc;
    sonuc.reserve(hesaplar_.size());
    for (const auto& h : hesaplar_) {
        sonuc.push_back(h.get());
    }
    std::sort(sonuc.begin(), sonuc.end(), [](const Hesap* a, const Hesap* b) {
        return a->bakiye() > b->bakiye();
    });
    return sonuc;
}

bool Banka::ornekVeriEkle() {
    if (ornekYuklendi_) {
        return false;
    }

    bugun_ = Tarih{2026, 11, 30};

    musteriEkle("M001", "Ayşe Yılmaz");
    musteriEkle("M002", "Mehmet Kaya");
    musteriEkle("M003", "Zeynep Demir");

    // Ortak vadesiz hesap: tek nesne, Banka + Ayşe + Mehmet tarafından shared_ptr ile paylaşılır
    auto ortak = std::make_shared<VadesizHesap>("TR0001", Para(0), Para::liradan(1000));
    ortak->paraYatir(Para::liradan(2000), Tarih{2026, 11, 2});
    ortak->paraCek(Para::liradan(750), Tarih{2026, 11, 17});
    hesapEkle(ortak);
    ortakEkle("TR0001", "M001");
    ortakEkle("TR0001", "M002");

    // Vadeli hesap
    auto vadeli =
        std::make_shared<VadeliHesap>("TR0002", Para(0), Tarih{2027, 5, 1}, 24.0);
    vadeli->paraYatir(Para::liradan(10000), Tarih{2026, 11, 1});
    hesapEkle(vadeli);
    ortakEkle("TR0002", "M003");

    // Kredi kartı hesabı
    auto kart = std::make_shared<KrediKartiHesabi>("TR0003", Para::liradan(15000), 4.25);
    kart->paraCek(Para::liradan(1800), Tarih{2026, 11, 10});
    kart->paraYatir(Para::liradan(300), Tarih{2026, 11, 20});
    hesapEkle(kart);
    ortakEkle("TR0003", "M001");

    ornekYuklendi_ = true;
    return true;
}

} // namespace banka
