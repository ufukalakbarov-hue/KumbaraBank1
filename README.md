# KumbaraBank — Banka Hesap Simülatörü

Karadeniz Teknik Üniversitesi — Bilgisayar Bilimleri  
**Yazılım Geliştirme I (BILB2001)** Dönem Projesi (2026–2027 Güz · C++20)

Müşterilerin hesap açıp para yatırdığı, çektiği ve havale yaptığı; vadesiz, vadeli ve kredi kartı hesaplarının kendi kurallarıyla çalıştığı, ortak hesapların birden fazla müşteri tarafından `std::shared_ptr` ile paylaşıldığı ve **"ay sonunu işlet"** komutuyla simülasyon takviminin ilerlediği C++20 konsol uygulamasıdır.

## Teslim Bilgisi
- **Çalışma biçimi:** Bireysel çalışma (tek kişilik teslim)
- **Seçilen proje:** Proje 3 — KumbaraBank (`namespace banka`)
- **Ad / Öğrenci No:** Ufug Alakbarov — 450760
- **Demo videosu:** `[Video bağlantısını buraya ekleyin]` *(3–5 dk, D5 gereği)*

## Proje Yapısı
```text
KumbaraBank/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── banka.hpp
│   ├── hatalar.hpp
│   ├── hesap.hpp
│   ├── islem.hpp
│   ├── kredi_karti_hesabi.hpp
│   ├── kuyruk.hpp
│   ├── musteri.hpp
│   ├── para.hpp
│   ├── sinirli_gunluk.hpp
│   ├── tarih.hpp
│   ├── vadeli_hesap.hpp
│   └── vadesiz_hesap.hpp
├── src/
│   ├── banka.cpp
│   ├── hesap.cpp
│   ├── islem.cpp
│   ├── kredi_karti_hesabi.cpp
│   ├── main.cpp
│   ├── musteri.cpp
│   ├── para.cpp
│   ├── tarih.cpp
│   ├── vadeli_hesap.cpp
│   └── vadesiz_hesap.cpp
├── tests/
│   └── testler.cpp
└── docs/
    ├── rapor.pdf
    ├── rapor.docx
    ├── sinif-diyagrami.png
    ├── sinif-diyagrami.mmd
    └── ornek-oturum.txt
```

## Gereksinimler
- C++20 destekli derleyici (`g++ 11+`, `clang++ 14+` veya `Visual Studio 2022`)
- CMake 3.20+
- Git ve bir GitHub hesabı

## Derleme, Çalıştırma ve Test

### Linux / macOS
```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

### Sanitizer ile Test (AddressSanitizer + UndefinedBehaviorSanitizer)
```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

### Windows (PowerShell / Visual Studio 2022)
Türkçe karakterlerin düzgün görünmesi için çalıştırmadan önce UTF-8 kod sayfasını açın:
```powershell
chcp 65001
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\uygulama.exe
ctest --test-dir build -C Debug --output-on-failure
```

## Örnek Veri (Menü Seçeneği `9`)
Simülasyon başlangıç tarihi **`2026-11-30`** olarak ayarlanır ve şu kayıtlar yüklenir:
- **Müşteriler:** `M001` Ayşe Yılmaz, `M002` Mehmet Kaya, `M003` Zeynep Demir
- **`TR0001` — Ortak Vadesiz Hesap:** Ayşe Yılmaz ve Mehmet Kaya tarafından paylaşılır (ek hesap limiti `1000,00 TL`). `2026-11-02` tarihinde `2000,00 TL` yatırılmış, `2026-11-17` tarihinde `750,00 TL` çekilmiştir (güncel bakiye **`1250,00 TL`**).
- **`TR0002` — Vadeli Hesap:** Zeynep Demir (`10000,00 TL`, vade `2027-05-01`, yıllık faiz `%24,00`). Vade dolmadan çekim reddedilir.
- **`TR0003` — Kredi Kartı Hesabı:** Ayşe Yılmaz (limit `15000,00 TL`, aylık gecikme faizi `%4,25`). `1800,00 TL` harcama ve `300,00 TL` ödeme sonrası bakiye **`-1500,00 TL`** (borç `1500,00 TL`).

`8) Ay sonunu işlet` seçildiğinde tarih **`2026-12-31`** olur; vadesiz hesaptan `5,00 TL` ücret düşer, vadeli hesaba aylık faiz eklenir ve ödenmemiş kredi kartı borcuna gecikme faizi uygulanır.

## Tamamlanan Zorunlu Gereksinimler (Z1–Z9)
- **Z1:** `Para` (kuruş cinsinden tamsayı, negatif destekli `<<`, `yuzde(double)`) ve `Tarih` (alan sıralı varsayılan `<=>`, `<<`, `>>`, artık yıl uyumlu `birAySonra()`)
- **Z2–Z3:** Soyut ve kopyalanamaz (`= delete`) `Hesap`; sanal olmayan `paraCek` ortak akışı, `protected virtual cekilebilirMi` kancası, saf sanal `aySonu` ve `ozet`
- **Z4:** `VadesizHesap`, `VadeliHesap`, `KrediKartiHesabi`
- **Z5:** `Banka` ve `Musteri` arasında `std::shared_ptr<Hesap>` ile paylaşılan ortak hesap sahipliği
- **Z6:** Önce çekim sonra yatırım mantığıyla atomik `Banka::havale`
- **Z7:** Kendi yazdığımız `Kuyruk<T>` (Rule of 5, `std::unique_ptr`, iteratif yıkım, `const_iterator`) ve onu **kompozisyonla** saran `SinirliGunluk<T>`
- **Z8:** `Para` operatörleri (`+`, `-`, `*`, `+=`, `-=`, `==`, `<=>`, `<<`) ve `Hesap` için sanal `ozet()` çağıran serbest `operator<<`
- **Z9:** Hatalı girişe dayanıklı konsol menüsü ve `ornekVeriEkle()`

## Tamamlanan Ek Puan Maddeleri (+13)
- **E1 (+3) — Hash tablosu:** `Banka::hesapIndeksi_` (`std::unordered_map<std::string, Hesap*>`) ile hesap numarasına göre O(1) gözlemci erişim.
- **E2 (+4) — İstisnalar ve güçlü garanti:** `BankaHatasi` tabanından `YetersizBakiye`, `HesapBulunamadi`, `VadeDolmadi`, `GecersizIslem`; `havaleGuvenli` hata fırlattığında iki hesabın da bakiyesi değişmez.
- **E3 (+3) — Öbek (`priority_queue`):** `Banka::enBuyukIslemler(10)` ile tüm hesaplardaki en büyük 10 işlem.
- **E5 (+3) — Raporlar:** Eksi bakiyeli hesaplar, toplam pozitif mevduat ve bakiyeye göre sıralı hesap listesi.

## Bilinen Sınırlar
- Veriler kural T6 gereği yalnızca çalışma sırasında bellekte tutulur (kalıcı dosya kaydı E6 bu sürümde eklenmemiştir).
- `Tarih` ve anahtar alanlarda (müşteri no, hesap no) ASCII değerler önerilir.
