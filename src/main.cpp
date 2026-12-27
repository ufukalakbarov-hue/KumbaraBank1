#include "banka.hpp"
#include "hatalar.hpp"
#include "kredi_karti_hesabi.hpp"
#include "vadeli_hesap.hpp"
#include "vadesiz_hesap.hpp"

#include <iostream>
#include <memory>
#include <sstream>
#include <string>

namespace {

std::string bosluklariKirp(const std::string& metin) {
    const std::size_t bas = metin.find_first_not_of(" \t\r\n");
    if (bas == std::string::npos) {
        return "";
    }
    const std::size_t bit = metin.find_last_not_of(" \t\r\n");
    return metin.substr(bas, bit - bas + 1);
}

bool satirOku(const std::string& istem, std::string& cikti) {
    std::cout << istem;
    if (!std::getline(std::cin, cikti)) {
        return false;
    }
    cikti = bosluklariKirp(cikti);
    return true;
}

bool menuSecimiOku(int& secim) {
    while (true) {
        std::cout << "Seçiminiz: ";
        std::string satir;
        if (!std::getline(std::cin, satir)) {
            return false;
        }
        std::istringstream iss(satir);
        int deger = 0;
        char fazlalik = '\0';
        if ((iss >> deger) && !(iss >> fazlalik)) {
            secim = deger;
            return true;
        }
        std::cout << "Lütfen geçerli bir sayı girin.\n";
    }
}

bool tutarOku(const std::string& istem, banka::Para& tutar) {
    while (true) {
        std::string satir;
        if (!satirOku(istem, satir)) {
            return false;
        }
        if (banka::Para::metindenOku(satir, tutar)) {
            return true;
        }
        std::cout << "Geçersiz tutar. Örnek: 500 veya 1250,50\n";
    }
}

bool oranOku(const std::string& istem, double& oran) {
    while (true) {
        std::string satir;
        if (!satirOku(istem, satir)) {
            return false;
        }
        for (char& ch : satir) {
            if (ch == ',') {
                ch = '.';
            }
        }
        std::istringstream iss(satir);
        double deger = 0.0;
        char fazlalik = '\0';
        if ((iss >> deger) && !(iss >> fazlalik) && deger >= 0.0) {
            oran = deger;
            return true;
        }
        std::cout << "Geçersiz oran. Sıfır veya pozitif bir sayı girin.\n";
    }
}

bool tarihOku(const std::string& istem, banka::Tarih& tarih) {
    while (true) {
        std::string satir;
        if (!satirOku(istem, satir)) {
            return false;
        }
        std::istringstream iss(satir);
        banka::Tarih aday{};
        char fazlalik = '\0';
        if ((iss >> aday) && !(iss >> fazlalik)) {
            tarih = aday;
            return true;
        }
        std::cout << "Geçersiz tarih. Biçim: YYYY AA GG (örnek: 2027 05 01)\n";
    }
}

void menuYazdir(const banka::Tarih& bugun) {
    std::cout << "\n====== KumbaraBank ====== (simülasyon tarihi: " << bugun << ")\n"
              << "1) Müşteri ekle       2) Hesap aç               3) Ortak hesaba ortak ekle\n"
              << "4) Para yatır         5) Para çek               6) Havale\n"
              << "7) Hesap özeti        8) Ay sonunu işlet        9) Örnek veri yükle\n"
              << "10) Raporlar          0) Çıkış\n";
}

void musteriEkleAkisi(banka::Banka& banka) {
    std::string musteriNo;
    std::string adSoyad;
    if (!satirOku("Müşteri no (ASCII, ör. M004): ", musteriNo) ||
        !satirOku("Ad Soyad: ", adSoyad)) {
        return;
    }
    if (banka.musteriEkle(musteriNo, adSoyad)) {
        std::cout << "Müşteri eklendi: " << adSoyad << " (" << musteriNo << ")\n";
    } else {
        std::cout << "Müşteri eklenemedi (boş bilgi veya aynı müşteri no zaten kayıtlı).\n";
    }
}

void hesapAcAkisi(banka::Banka& banka) {
    std::string musteriNo;
    if (!satirOku("Sahip müşteri no: ", musteriNo)) {
        return;
    }
    if (banka.musteriBul(musteriNo) == nullptr) {
        std::cout << "Müşteri bulunamadı: " << musteriNo << '\n';
        return;
    }

    std::cout << "Hesap türü: 1) Vadesiz  2) Vadeli  3) Kredi Kartı\n";
    int tur = 0;
    if (!menuSecimiOku(tur)) {
        return;
    }

    std::string hesapNo;
    if (!satirOku("Hesap no (ör. TR0004): ", hesapNo)) {
        return;
    }
    if (hesapNo.empty() || banka.hesapBul(hesapNo) != nullptr) {
        std::cout << "Geçersiz veya zaten kullanılan hesap numarası.\n";
        return;
    }

    std::shared_ptr<banka::Hesap> yeniHesap;
    if (tur == 1) {
        banka::Para bakiye;
        banka::Para ekHesap;
        if (!tutarOku("Başlangıç bakiyesi (TL): ", bakiye) ||
            !tutarOku("Ek hesap limiti (TL): ", ekHesap)) {
            return;
        }
        if (bakiye < banka::Para(0) || ekHesap < banka::Para(0)) {
            std::cout << "Başlangıç bakiyesi ve ek hesap limiti negatif olamaz.\n";
            return;
        }
        yeniHesap = std::make_shared<banka::VadesizHesap>(hesapNo, bakiye, ekHesap);
    } else if (tur == 2) {
        banka::Para bakiye;
        banka::Tarih vade{};
        double yillikFaiz = 0.0;
        if (!tutarOku("Başlangıç bakiyesi (TL): ", bakiye) ||
            !tarihOku("Vade tarihi (YYYY AA GG): ", vade) ||
            !oranOku("Yıllık faiz oranı (%): ", yillikFaiz)) {
            return;
        }
        if (bakiye < banka::Para(0)) {
            std::cout << "Vadeli hesap bakiyesi negatif olamaz.\n";
            return;
        }
        yeniHesap = std::make_shared<banka::VadeliHesap>(hesapNo, bakiye, vade, yillikFaiz);
    } else if (tur == 3) {
        banka::Para limit;
        double gecikme = 0.0;
        if (!tutarOku("Kart limiti (TL): ", limit) ||
            !oranOku("Aylık gecikme faizi (%): ", gecikme)) {
            return;
        }
        if (limit <= banka::Para(0)) {
            std::cout << "Kart limiti sıfırdan büyük olmalıdır.\n";
            return;
        }
        yeniHesap = std::make_shared<banka::KrediKartiHesabi>(hesapNo, limit, gecikme);
    } else {
        std::cout << "Geçersiz hesap türü seçimi.\n";
        return;
    }

    if (banka.hesapEkle(yeniHesap) && banka.ortakEkle(hesapNo, musteriNo)) {
        std::cout << "Hesap açıldı: " << *yeniHesap << '\n';
    } else {
        std::cout << "Hesap açılamadı.\n";
    }
}

void ortakEkleAkisi(banka::Banka& banka) {
    std::string hesapNo;
    std::string musteriNo;
    if (!satirOku("Hesap no: ", hesapNo) || !satirOku("Eklenecek müşteri no: ", musteriNo)) {
        return;
    }
    if (banka.ortakEkle(hesapNo, musteriNo)) {
        std::cout << "Ortak eklendi. Güncel sahipler: ";
        const auto sahipler = banka.hesapSahipleri(hesapNo);
        for (std::size_t i = 0; i < sahipler.size(); ++i) {
            if (i > 0) {
                std::cout << ", ";
            }
            std::cout << sahipler[i];
        }
        std::cout << '\n';
    } else {
        std::cout << "Ortak eklenemedi (hesap/müşteri bulunamadı veya zaten bağlı).\n";
    }
}

void paraYatirAkisi(banka::Banka& banka) {
    std::string hesapNo;
    banka::Para tutar;
    if (!satirOku("Hesap no: ", hesapNo) || !tutarOku("Tutar (TL): ", tutar)) {
        return;
    }
    try {
        banka.paraYatirGuvenli(hesapNo, tutar);
        const banka::Hesap* h = banka.hesapBul(hesapNo);
        std::cout << "İşlem başarılı. Güncel bakiye: " << h->bakiye() << '\n';
    } catch (const banka::BankaHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

void paraCekAkisi(banka::Banka& banka) {
    std::string hesapNo;
    banka::Para tutar;
    if (!satirOku("Hesap no: ", hesapNo) || !tutarOku("Tutar (TL): ", tutar)) {
        return;
    }
    try {
        banka.paraCekGuvenli(hesapNo, tutar);
        const banka::Hesap* h = banka.hesapBul(hesapNo);
        std::cout << "İşlem başarılı. Güncel bakiye: " << h->bakiye() << '\n';
    } catch (const banka::BankaHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

void havaleAkisi(banka::Banka& banka) {
    std::string kaynakNo;
    std::string hedefNo;
    banka::Para tutar;
    if (!satirOku("Kaynak hesap no: ", kaynakNo) ||
        !satirOku("Hedef hesap no: ", hedefNo) ||
        !tutarOku("Tutar (TL): ", tutar)) {
        return;
    }
    try {
        banka.havaleGuvenli(kaynakNo, hedefNo, tutar);
        std::cout << "Havale tamamlandı: " << kaynakNo << " -> " << hedefNo
                  << " (" << tutar << ")\n";
    } catch (const banka::BankaHatasi& hata) {
        std::cout << "Havale başarısız: " << hata.what() << '\n';
    }
}

void hesapOzetiAkisi(const banka::Banka& banka) {
    std::string hesapNo;
    if (!satirOku("Hesap no: ", hesapNo)) {
        return;
    }
    const banka::Hesap* hesap = banka.hesapBul(hesapNo);
    if (hesap == nullptr) {
        std::cout << "Hesap bulunamadı: " << hesapNo << '\n';
        return;
    }

    std::cout << *hesap << '\n';
    const auto sahipler = banka.hesapSahipleri(hesapNo);
    std::cout << "Sahipler: ";
    if (sahipler.empty()) {
        std::cout << "(tanımsız)";
    } else {
        for (std::size_t i = 0; i < sahipler.size(); ++i) {
            if (i > 0) {
                std::cout << ", ";
            }
            std::cout << sahipler[i];
        }
    }
    std::cout << '\n';

    std::cout << "Son işlemler (eskiden yeniye):\n";
    if (hesap->gunluk().bosMu()) {
        std::cout << "  (işlem kaydı yok)\n";
        return;
    }
    for (const auto& islem : hesap->gunluk()) {
        std::cout << "  " << islem << '\n';
    }
}

void raporlarAkisi(const banka::Banka& banka) {
    std::cout << "\n--- Banka Raporları ---\n";
    std::cout << "Müşteri sayısı: " << banka.musteriler().size()
              << " | Hesap sayısı: " << banka.hesaplar().size() << '\n';
    std::cout << "Toplam pozitif mevduat: " << banka.toplamMevduat() << '\n';

    std::cout << "\nMüşteriler:\n";
    if (banka.musteriler().empty()) {
        std::cout << "  (kayıtlı müşteri yok)\n";
    } else {
        for (const auto& m : banka.musteriler()) {
            std::cout << "  " << m.musteriNo() << " - " << m.adSoyad()
                      << " (" << m.hesapSayisi() << " hesap)\n";
        }
    }

    std::cout << "\nEksi bakiyeli hesaplar:\n";
    const auto eksi = banka.eksiBakiyeliHesaplar();
    if (eksi.empty()) {
        std::cout << "  (eksi bakiyeli hesap yok)\n";
    } else {
        for (const auto* h : eksi) {
            std::cout << "  " << *h << '\n';
        }
    }

    std::cout << "\nBakiyeye göre sıralı hesaplar (büyükten küçüğe):\n";
    const auto sirali = banka.bakiyeyeGoreSiraliHesaplar();
    if (sirali.empty()) {
        std::cout << "  (hesap yok)\n";
    } else {
        for (const auto* h : sirali) {
            std::cout << "  " << *h << '\n';
        }
    }

    std::cout << "\nEn büyük 10 işlem (öbek ile):\n";
    const auto buyuk = banka.enBuyukIslemler(10);
    if (buyuk.empty()) {
        std::cout << "  (işlem yok)\n";
    } else {
        for (std::size_t i = 0; i < buyuk.size(); ++i) {
            std::cout << "  " << (i + 1) << ". [" << buyuk[i].hesapNo << "] "
                      << buyuk[i].islem << '\n';
        }
    }
}

} // namespace

int main() {
    banka::Banka banka(banka::Tarih{2026, 11, 30});

    while (true) {
        menuYazdir(banka.tarih());
        int secim = -1;
        if (!menuSecimiOku(secim)) {
            std::cout << "\nProgram sonlandırıldı.\n";
            break;
        }

        switch (secim) {
            case 1:
                musteriEkleAkisi(banka);
                break;
            case 2:
                hesapAcAkisi(banka);
                break;
            case 3:
                ortakEkleAkisi(banka);
                break;
            case 4:
                paraYatirAkisi(banka);
                break;
            case 5:
                paraCekAkisi(banka);
                break;
            case 6:
                havaleAkisi(banka);
                break;
            case 7:
                hesapOzetiAkisi(banka);
                break;
            case 8: {
                const std::size_t adet = banka.aySonunuIslet();
                std::cout << "Ay sonu işlendi (yeni tarih " << banka.tarih()
                          << "): " << adet << " hesap güncellendi.\n";
                break;
            }
            case 9:
                if (banka.ornekVeriEkle()) {
                    std::cout << "Örnek müşteriler ve hesaplar yüklendi (tarih: "
                              << banka.tarih() << ").\n";
                } else {
                    std::cout << "Örnek veri zaten yüklenmiş.\n";
                }
                break;
            case 10:
                raporlarAkisi(banka);
                break;
            case 0:
                std::cout << "Çıkış yapılıyor.\n";
                return 0;
            default:
                std::cout << "Geçersiz seçim. Lütfen 0-10 arası bir sayı girin.\n";
                break;
        }
    }

    return 0;
}
