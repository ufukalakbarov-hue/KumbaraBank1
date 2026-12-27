#include "banka.hpp"
#include "hatalar.hpp"
#include "hesap.hpp"
#include "kredi_karti_hesabi.hpp"
#include "kuyruk.hpp"
#include "musteri.hpp"
#include "para.hpp"
#include "sinirli_gunluk.hpp"
#include "tarih.hpp"
#include "vadeli_hesap.hpp"
#include "vadesiz_hesap.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <vector>

static_assert(!std::is_copy_constructible_v<banka::Hesap>,
              "Hesap kopyalanamamalıdır (= delete)");
static_assert(!std::is_copy_assignable_v<banka::Hesap>,
              "Hesap kopya ataması yapılamamalıdır (= delete)");
static_assert(!std::is_copy_constructible_v<banka::Banka>,
              "Banka kopyalanamamalıdır (= delete)");

namespace {

void testPara() {
    using banka::Para;

    assert((Para(1250) * 3).yaziya() == "37,50 TL");
    assert((3 * Para(5)).yaziya() == "0,15 TL");
    assert(Para(100) < Para(250));
    assert(Para(-90000).yaziya() == "-900,00 TL");
    assert(Para(-5).yaziya() == "-0,05 TL");
    assert(Para(0).yaziya() == "0,00 TL");

    Para toplam(100);
    toplam += Para(250);
    assert(toplam == Para(350));
    toplam -= Para(50);
    assert(toplam == Para(300));
    assert(Para(100000).yuzde(1.5) == Para(1500));
    assert(Para(100000).yuzde(1.5).yaziya() == "15,00 TL");

    Para okunan;
    assert(Para::metindenOku("1250,50", okunan) && okunan == Para(125050));
    assert(Para::metindenOku("500.5", okunan) && okunan == Para(50050));
    assert(Para::metindenOku("-42,07", okunan) && okunan == Para(-4207));
    assert(!Para::metindenOku("abc", okunan));
    assert(!Para::metindenOku("12,345", okunan));
    assert(!Para::metindenOku("", okunan));
}

void testTarih() {
    using banka::Tarih;

    assert((Tarih{2026, 11, 26} > Tarih{2026, 11, 23}));
    assert((Tarih{2025, 12, 1} > Tarih{2025, 1, 2}));
    assert((Tarih{2026, 11, 30}.birAySonra() == Tarih{2026, 12, 31}));
    assert((Tarih{2026, 12, 31}.birAySonra() == Tarih{2027, 1, 31}));
    assert((Tarih{2024, 1, 31}.birAySonra() == Tarih{2024, 2, 29})); // artık yıl
    assert((Tarih{2026, 1, 31}.birAySonra() == Tarih{2026, 2, 28}));
    assert((Tarih{2026, 11, 15}.birAySonra() == Tarih{2026, 12, 15}));

    assert((Tarih{2026, 2, 28}.gecerliMi()));
    assert(!(Tarih{2026, 2, 29}.gecerliMi()));
    assert((Tarih{2024, 2, 29}.gecerliMi()));

    std::istringstream giris("2026 11 23");
    Tarih t{};
    assert(giris >> t);
    assert(t.yaziya() == "2026-11-23");

    std::istringstream hatali("2026 13 01");
    assert(!(hatali >> t));
}

void testKuyrukVeSinirliGunluk() {
    banka::Kuyruk<int> k;
    assert(k.bosMu());
    assert(k.boyut() == 0);

    bool hataAlindi = false;
    try {
        (void)k.on();
    } catch (const std::out_of_range&) {
        hataAlindi = true;
    }
    assert(hataAlindi);

    hataAlindi = false;
    try {
        k.cikar();
    } catch (const std::out_of_range&) {
        hataAlindi = true;
    }
    assert(hataAlindi);

    k.ekle(10);
    assert(k.boyut() == 1);
    assert(k.on() == 10);
    k.cikar();
    assert(k.bosMu());

    for (int i = 1; i <= 5; ++i) {
        k.ekle(i);
    }
    assert(k.boyut() == 5);
    assert(k.on() == 1);

    // Derin kopya ve taşıma sınaması (Rule of 5)
    banka::Kuyruk<int> kopya = k;
    k.cikar();
    assert(k.on() == 2);
    assert(kopya.on() == 1);
    assert(kopya.boyut() == 5);

    banka::Kuyruk<int> tasinan = std::move(kopya);
    assert(tasinan.boyut() == 5);
    assert(kopya.bosMu());
    kopya.ekle(99);
    assert(kopya.on() == 99 && kopya.boyut() == 1);

    // SinirliGunluk: kapasitesi 3 olan günlüğe 1..5 eklenince 3, 4, 5 kalmalı
    banka::SinirliGunluk<int> gunluk(3);
    for (int i = 1; i <= 5; ++i) {
        gunluk.ekle(i);
    }
    std::vector<int> degerler;
    const auto& sabitGunluk = gunluk;
    for (int x : sabitGunluk) {
        degerler.push_back(x);
    }
    assert((degerler == std::vector<int>{3, 4, 5}));

    // Sınır durumu: kapasite 0
    banka::SinirliGunluk<int> sifirGunluk(0);
    sifirGunluk.ekle(42);
    assert(sifirGunluk.bosMu());
}

void testHesapTurleri() {
    using namespace banka;
    const Tarih bugun{2026, 11, 30};

    // Vadesiz: 200 TL bakiye + 1000 TL ek hesap -> 1100 çekilir (-900), 1300 çekilemez
    VadesizHesap vadesiz("TR1001", Para::liradan(200), Para::liradan(1000));
    assert(vadesiz.paraCek(Para::liradan(1100), bugun));
    assert(vadesiz.bakiye() == Para::liradan(-900));
    assert(!vadesiz.paraCek(Para::liradan(1300), bugun));
    assert(!vadesiz.paraCek(Para(0), bugun));
    assert(!vadesiz.paraCek(Para::liradan(-10), bugun));
    assert(vadesiz.bakiye() == Para::liradan(-900));

    vadesiz.aySonu(bugun.birAySonra());
    assert(vadesiz.bakiye() == Para::liradan(-905));

    // Serbest operator<< sanal ozet() çağırır
    std::ostringstream oss;
    const Hesap& ref = vadesiz;
    oss << ref;
    assert(oss.str().find("[Vadesiz] TR1001") != std::string::npos);

    // Vadeli: vade öncesi çekim reddedilir, ay sonunda faiz eklenir
    VadeliHesap vadeli("TR1002", Para::liradan(10000), Tarih{2027, 5, 1}, 24.0);
    assert(!vadeli.paraCek(Para::liradan(500), bugun));
    vadeli.aySonu(Tarih{2026, 12, 31});
    assert(vadeli.bakiye() == Para::liradan(10200)); // 10000 * (%24/12) = 200 TL
    assert(vadeli.paraCek(Para::liradan(200), Tarih{2027, 5, 1}));
    assert(vadeli.bakiye() == Para::liradan(10000));

    // Kredi kartı: limit kontrolü, borç ödeme ve gecikme faizi
    KrediKartiHesabi kart("TR1003", Para::liradan(5000), 4.0);
    assert(kart.paraCek(Para::liradan(2000), bugun));
    assert(kart.borc() == Para::liradan(2000));
    assert(kart.kullanilabilirLimit() == Para::liradan(3000));
    assert(!kart.paraCek(Para::liradan(4000), bugun));
    assert(kart.paraYatir(Para::liradan(500), bugun));
    assert(kart.borc() == Para::liradan(1500));
    kart.aySonu(Tarih{2026, 12, 31});
    assert(kart.borc() == Para::liradan(1560)); // 1500 * %4 = 60 TL gecikme faizi
}

void testOrtakHesapVeBanka() {
    using namespace banka;
    Banka banka(Tarih{2026, 11, 30});
    assert(banka.musteriEkle("M1", "Ayşe Yılmaz"));
    assert(banka.musteriEkle("M2", "Mehmet Kaya"));

    auto ortak = std::make_shared<VadesizHesap>("TR0001", Para(0), Para::liradan(1000));
    assert(banka.hesapEkle(ortak));
    assert(banka.ortakEkle("TR0001", "M1"));
    assert(banka.ortakEkle("TR0001", "M2"));
    assert(!banka.ortakEkle("TR0001", "M2")); // tekrar bağlanmaz
    assert(ortak.use_count() == 4);           // ortak, banka, M1, M2

    Musteri* ayse = banka.musteriBul("M1");
    Musteri* mehmet = banka.musteriBul("M2");
    assert(ayse != nullptr && mehmet != nullptr);
    assert(ayse->hesap(0).paraYatir(Para::liradan(2000), banka.tarih()));
    assert(mehmet->hesap(0).bakiye() == Para::liradan(2000));
    assert(banka.hesapSahipleri("TR0001").size() == 2);

    // E1: O(1) hash arama
    assert(banka.hesapBul("TR0001") == ortak.get());
    assert(banka.hesapBul("YOK") == nullptr);
}

void testHavaleVeGucluGaranti() {
    using namespace banka;
    Banka banka(Tarih{2026, 11, 30});
    assert(banka.ornekVeriEkle());
    assert(!banka.ornekVeriEkle()); // ikinci kez yüklenmez

    Hesap* tr1 = banka.hesapBul("TR0001");
    Hesap* tr2 = banka.hesapBul("TR0002");
    Hesap* tr3 = banka.hesapBul("TR0003");
    assert(tr1 != nullptr && tr2 != nullptr && tr3 != nullptr);

    assert(tr1->bakiye() == Para::liradan(1250));
    assert(tr2->bakiye() == Para::liradan(10000));
    assert(tr3->bakiye() == Para::liradan(-1500));

    // Aynı hesaba ve sıfır/negatif tutarla havale reddedilir
    assert(!banka.havale("TR0001", "TR0001", Para::liradan(100)));
    assert(!banka.havale("TR0001", "TR0002", Para(0)));
    assert(!banka.havale("TR0001", "TR0002", Para::liradan(-50)));

    // Yetersiz bakiye (1250 + 1000 ek hesap = 2250 limit): 3000 reddedilir, iki bakiye değişmez
    assert(!banka.havale("TR0001", "TR0002", Para::liradan(3000)));
    assert(tr1->bakiye() == Para::liradan(1250));
    assert(tr2->bakiye() == Para::liradan(10000));

    // E2: YetersizBakiye istisnası ve güçlü garanti
    bool yakalandi = false;
    try {
        banka.havaleGuvenli("TR0001", "TR0002", Para::liradan(3000));
    } catch (const YetersizBakiye&) {
        yakalandi = true;
    }
    assert(yakalandi);
    assert(tr1->bakiye() == Para::liradan(1250));
    assert(tr2->bakiye() == Para::liradan(10000));

    // E2: Vadeli hesaptan vade öncesi havale -> VadeDolmadi
    yakalandi = false;
    try {
        banka.havaleGuvenli("TR0002", "TR0001", Para::liradan(500));
    } catch (const VadeDolmadi&) {
        yakalandi = true;
    }
    assert(yakalandi);
    assert(tr1->bakiye() == Para::liradan(1250));
    assert(tr2->bakiye() == Para::liradan(10000));

    // E2: Olmayan hesap -> HesapBulunamadi
    yakalandi = false;
    try {
        banka.havaleGuvenli("TR0001", "TR9999", Para::liradan(100));
    } catch (const HesapBulunamadi&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // Başarılı havale
    assert(banka.havale("TR0001", "TR0003", Para::liradan(250)));
    assert(tr1->bakiye() == Para::liradan(1000));
    assert(tr3->bakiye() == Para::liradan(-1250));

    // E3 ve E5 rapor kontrolleri
    assert(banka.eksiBakiyeliHesaplar().size() == 1);
    assert(banka.toplamMevduat() == Para::liradan(11000));
    const auto sirali = banka.bakiyeyeGoreSiraliHesaplar();
    assert(sirali.size() == 3 && sirali[0]->no() == "TR0002" && sirali[2]->no() == "TR0003");
    const auto buyuk = banka.enBuyukIslemler(3);
    assert(buyuk.size() == 3 && buyuk[0].islem.tutar == Para::liradan(10000));

    // Ay sonu işletme kontrolü (2026-11-30 -> 2026-12-31)
    assert(banka.aySonunuIslet() == 3);
    assert((banka.tarih() == Tarih{2026, 12, 31}));
    assert(tr1->bakiye() == Para::liradan(995));      // -5 TL ücret
    assert(tr2->bakiye() == Para::liradan(10200));    // +200 TL faiz
    assert(tr3->bakiye() == Para(-130313));           // 1250 * %4.25 = 53,125 -> 53,13 TL
}

} // namespace

int main() {
    testPara();
    testTarih();
    testKuyrukVeSinirliGunluk();
    testHesapTurleri();
    testOrtakHesapVeBanka();
    testHavaleVeGucluGaranti();

    std::cout << "Tüm KumbaraBank testleri başarıyla geçti.\n";
    return 0;
}
