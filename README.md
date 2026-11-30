# 📘 Panduan Tugas Besar: Kamus Gimmick C++ (GUI & Easter Egg)

Selamat datang di repositori resmi **Tugas Besar Praktikum Struktur Data**.

Tugas besar ini menantang setiap kelompok untuk membangun aplikasi desktop **Kamus Gimmick Dwibahasa (Indonesia ⇄ Inggris)** menggunakan bahasa **C++**. Aplikasi ini dilengkapi dengan antarmuka grafis (**GUI**) dan mekanisme **Easter Egg (Gimmick)** yang akan memicu aksi visual tersembunyi (gambar meme, audio, animasi teks, atau efek khusus) ketika kata-kata tertentu dimasukkan.

---

## 🎯 Tujuan Pembelajaran
1. **Pemahaman Pointer & Alokasi Memori**: Mengelola alokasi memori dinamis (`new` / `delete`) secara manual tanpa memory leak.
2. **Implementasi Struktur Data Tingkat Lanjut Mandiri (*From Scratch*)**:
   - Membangun **Red-Black Tree (RBT)** lengkap dengan operasi rotasi dan penyeimbangan (*balancing*), **ATAU**
   - Membangun **Custom Hash Map** lengkap dengan fungsi hash, resolusi tabrakan (*collision handling*), dan *dynamic rehashing*.
3. **Penerapan Object-Oriented Programming (OOP) C++**: Memanfaatkan konsep *Inheritance* dan *Polymorphism* (Abstract Class / Virtual Functions) untuk mengelola aneka ragam aksi Easter Egg secara modular.
4. **Pengembangan GUI Modern C++**: Menghubungkan logika algoritma dengan antarmuka visual berbasis desktop.

---

## ⚠️ Aturan Ketat (Non-Negotiable)
- **DILARANG KERAS** menggunakan kontainer bawaan C++ STL seperti `std::map`, `std::unordered_map`, `std::set`, atau `std::multimap` untuk struktur data utama kamus!
- Seluruh struktur data pencarian wajib diimplementasikan dari nol menggunakan class/struct, pointer, dan algoritma penyeimbangan/hashing buatan kelompok sendiri.
- Penggunaan library STL lain yang diperbolehkan hanyalah: `std::string`, `std::vector` (hanya untuk penampung sekunder/buffer data non-kamus), `std::ifstream` (file I/O), dan `std::cout`.

---

## 👥 Pembagian 9 Kelompok & 9 Tema Unik

Untuk menjamin orisinalitas dan mencegah kesamaan antar kelompok, kelas dibagi menjadi **9 Kelompok** dengan **9 Tema Kamus Unik** serta alokasi struktur data seimbang:

| No | Kelompok | Tema Kamus | Struktur Data Utama | Karakteristik & Vibes UI |
|:---:|:---:|:---|:---:|:---|
| **1** | Kelompok 1 | **The Programmer's Nightmare** *(Istilah Coding & IT ⇄ Indo)* | **Red-Black Tree** | Dark Mode, Matrix green terminal, hacker aesthetic. |
| **2** | Kelompok 2 | **Gamers Assemble** *(Istilah Gaming & Esports ⇄ Indo)* | **Red-Black Tree** | Retro 8-bit, neon cyberpunk, game HUD layout. |
| **3** | Kelompok 3 | **Jaksel Overthinking** *(Slang Gaul Jaksel ⇄ English Baku)* | **Red-Black Tree** | Minimalist aesthetic, warna pastel Instagrammable. |
| **4** | Kelompok 4 | **Wibu & Otaku Sanctuary** *(Istilah Anime/Manga ⇄ Indo)* | **Red-Black Tree** | Manga panel style, speed lines komik jepang. |
| **5** | Kelompok 5 | **Campus Survival Guide** *(Derita Mahasiswa & Kuliah ⇄ English)* | **Red-Black Tree** | Sticky notes, binder bergaris, panic boss key. |
| **6** | Kelompok 6 | **Gen-Z Brainrot** *(Slang Internet Gen-Z ⇄ Bahasa Baku)* | **Custom Hash Map** | Vibrant TikTok style, meme sound effects, chaotic font. |
| **7** | Kelompok 7 | **Medical Emergency** *(Istilah Medis & Kedokteran ⇄ Bahasa Awam)* | **Custom Hash Map** | Monitor EKG pasien, putih-cyan steril, grafik denyut. |
| **8** | Kelompok 8 | **To The Moon** *(Kripto, Saham & Finansial ⇄ Indo)* | **Custom Hash Map** | Candlestick bursa saham, roket to the moon, money fx. |
| **9** | Kelompok 9 | **Chef's Kitchen** *(Kuliner Dunia & Masak ⇄ Bahasa Warung)* | **Custom Hash Map** | Papan kayu restoran, oranye-cokelat hangat, api masakan. |

---

## 💡 Rincian Spesifikasi Setiap Tema (CONTOH DAN TIDAK BOLEH SAMA)

### Kelompok 1: *The Programmer's Nightmare*
- **Contoh Kata Kunci**: `segfault`, `merge conflict`, `spaghetti code`, `production`, `revisi`, `memory leak`, `infinite loop`.
- **Ide Easter Egg**:
  - Simulasi *Fake Blue Screen of Death (BSOD)* di area gimmick.
  - Efek teks Matrix berjatuhan hijau terang.
  - Meme StackOverflow / meme *"It works on my machine"*.

### Kelompok 2: *Gamers Assemble*
- **Contoh Kata Kunci**: `clutch`, `smurf`, `rage quit`, `nerf`, `afk`, `gank`, `respawn`.
- **Ide Easter Egg**:
  - Suara audio *"Mission Passed - Respect +"* atau suara *"Defeat"*.
  - Animasi pixel art karakter game bergerak.
  - Mini-game refleks 5 detik (tombol bergerak yang harus diklik).

### Kelompok 3: *Jaksel Overthinking*
- **Contoh Kata Kunci**: `which is`, `literally`, `salty`, `ghosting`, `spill`, `burnout`, `prefer`.
- **Ide Easter Egg**:
  - Suara potongan audio podcaster *"Ya gitu deh ya..."*.
  - Efek layar bergoyang (*shake screen*) saat kata `salty` atau `burnout`.
  - Gambar meme secangkir kopi senja dengan kutipan sarkas.

### Kelompok 4: *Wibu & Otaku Sanctuary*
- **Contoh Kata Kunci**: `isekai`, `tsundere`, `nakama`, `chuu2byou`, `senpai`, `wibu`, `waifu`.
- **Ide Easter Egg**:
  - Sound effect *"Nani?!"* atau efek lagu meme Jojo *"To be continued"*.
  - Garis efek kecepatan (*speed lines*) anime di panel visual.
  - Pop-up gambar karakter anime dengan ekspresi lucu.

### Kelompok 5: *Campus Survival Guide*
- **Contoh Kata Kunci**: `titip absen`, `dospem`, `sks`, `plagiasi`, `skripsi`, `semhas`, `revisi`.
- **Ide Easter Egg**:
  - Suara instrumen horor saat mencari kata `dospem` atau `revisi`.
  - **Fitur "Boss Key"**: tombol darurat yang jika ditekan langsung menyamarkan aplikasi menjadi spreadsheet Excel palsu.
  - Meme tangisan mahasiswa semester akhir.

### Kelompok 6: *Gen-Z Brainrot*
- **Contoh Kata Kunci**: `skibidi`, `rizz`, `sigma`, `gyatt`, `fanum tax`, `mewing`, `edge`.
- **Ide Easter Egg**:
  - Sound effect *vine boom sound* yang kencang.
  - Gambar meme GigaChad / pose mewing langsung memenuhi area gimmick.
  - Efek teks berkedip dan bergoyang.

### Kelompok 7: *Medical Emergency*
- **Contoh Kata Kunci**: `insomnia`, `amnesia`, `vertigo`, `cardiac arrest`, `placebo`, `migrain`.
- **Ide Easter Egg**:
  - Grafik garis EKG detak jantung berdenyut (menjadi *flatline* jika kata kritis).
  - Suara detak jantung berdegup kencang (`heartbeat.wav`).
  - Tampilan visual gambar rontgen / X-ray transparan di area gimmick.

### Kelompok 8: *To The Moon*
- **Contoh Kata Kunci**: `rugpull`, `bullish`, `bearish`, `fomo`, `to the moon`, `hodl`, `margin call`.
- **Ide Easter Egg**:
  - Suara mesin kasir *"Ka-ching!"* dan animasi uang beterbangan saat kata `bullish`.
  - Grafik merah terjun bebas saat kata `rugpull` atau `loss`.
  - Meme Dogecoin roket meluncur ke luar angkasa.

### Kelompok 9: *Chef's Kitchen*
- **Contoh Kata Kunci**: `flambé`, `al dente`, `sauté`, `sous vide`, `garnish`, `marinate`, `caramelize`.
- **Ide Easter Egg**:
  - Animasi kobaran api membakar area gimmick saat kata `flambé`.
  - Meme suara Gordon Ramsay teriak *"It's RAW!"*.
  - Efek visual asap wajan atau pisau memotong bahan masakan.

---

## 🎨 ARAHAN KUSTOMISASI UI & KREATIVITAS

Setiap kelompok **bebas memilih pendekatan pengembangan antarmuka (UI/UX)**:
1. **Menggunakan Template UI yang Disediakan**: Memanfaatkan starter template Dear ImGui + SDL2 yang ada di repositori ini, lalu merancang layout, tombol, input, dan panelnya sendiri.
2. **Membuat UI Sendiri dari Nol**: Menggunakan pustaka GUI C++ lain pilihan kelompok (seperti Qt, Raylib, wxWidgets, SFML, dll).

> 💡 **Ketentuan UI**:  
> Mahasiswa bebas mau memakai template UI yang disediakan atau membuat UI sendiri dari nol. Yang terpenting, setiap kelompok wajib membuat antarmuka (UI/UX) yang kreatif, menarik, dan selaras dengan tema kelompok masing-masing!

---

## 🛠️ Spesifikasi Teknis Struktur Data

### 🌲 Jalur Red-Black Tree (RBT) — Kelompok 1 s.d. 5
- Setiap node wajib memiliki field:
  - `key` (kata kunci, case-insensitive)
  - `translation` (arti kata)
  - `gimmick` (pointer ke instance `EasterEgg*`)
  - `color` (`RED` / `BLACK`)
  - `left`, `right`, `parent` pointer
- Mahasiswa wajib melengkapi:
  - Prosedur **Rotasi Kiri** (*Left Rotation*) dan **Rotasi Kanan** (*Right Rotation*).
  - Prosedur **Penyeimbangan Insert** (*Insert Fix-up*) untuk mengatasi *Red-Red Violation*.
  - Menjaga 5 Properti Dasar RBT (Akar selalu hitam, daun NIL hitam, anak dari node merah selalu hitam, dan black-height seimbang).

### 🗄️ Jalur Custom Hash Map — Kelompok 6 s.d. 9
- Setiap elemen disimpan dalam hash table dengan ukuran dinamis:
- Mahasiswa wajib melengkapi:
  - **Fungsi Hash Mandiri** (misal algoritma *djb2*, *Polynomial Rolling*, atau *FNV-1a*).
  - **Penanganan Tabrakan (*Collision Handling*)**:
    - *Separate Chaining* (menggunakan *Custom Linked List* mandiri), **ATAU**
    - *Open Addressing* (*Linear Probing* / *Quadratic Probing* / *Double Hashing*).
  - **Dynamic Rehashing**: Ketika *load factor* ($\alpha > 0.75$), kapasitas tabel digandakan (ke bilangan prima berikutnya) dan seluruh node lama dipindahkan ke posisi hash baru.

---

## 🎭 Desain Kode Easter Egg (OOP Polymorphism)
Untuk menjaga agar kode bersih dan tidak berantakan dengan tumpukan ratusan `if-else`, seluruh aksi Easter Egg wajib mengimplementasikan interface abstrak `EasterEgg` yang berada di `include/EasterEgg.hpp`:

```cpp
class EasterEgg {
public:
    virtual ~EasterEgg() = default;
    virtual void renderUI(SDL_Renderer* renderer) = 0;
};
```

Contoh pembuatan Easter Egg baru:
```cpp
class MemeEasterEgg : public EasterEgg {
    // Memuat gambar dan menampilkan teks/meme di layar ImGui
    void renderUI(SDL_Renderer* renderer) override {
        ImGui::TextColored(ImVec4(1, 0.8, 0, 1), "[EASTER EGG ACTIVE!]");
        ImGui::Image((ImTextureID)(intptr_t)texture, ImVec2(300, 200));
    }
};
```

---

## 🚀 Panduan Kompilasi & Menjalankan Template Skeleton

Template skeleton ini sudah dilengkapi dengan library GUI **Dear ImGui** dan **SDL2** yang sangat ringan, tanpa perlu menginstal SDK raksasa.

### Prasyarat:
- **Linux (Ubuntu/Debian)**:
  ```bash
  sudo apt update
  sudo apt install g++ make libsdl2-dev
  ```
- **macOS**:
  ```bash
  brew install sdl2 make
  ```
- **Windows**:
  - Gunakan **MSYS2** (disarankan) dan jalankan: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2 make`
  - Atau gunakan **Visual Studio** / **CLion** via `CMakeLists.txt`.

### 1. Kompilasi & Jalankan dengan Makefile (Linux & macOS)
```bash
# Kompilasi aplikasi
make

# Jalankan aplikasi
make run

# Bersihkan build
make clean
```

### 2. Kompilasi & Jalankan dengan CMake (Cross-Platform)
```bash
mkdir build && cd build
cmake ..
cmake --build .

# Jalankan executable
./kamus_app        # (Linux / Mac)
kamus_app.exe      # (Windows)
```

---

## 📊 Rubrik Penilaian (Total: 100% + 10% Bonus)

| Kategori | Bobot | Indikator Penilaian |
| :--- | :---: | :--- |
| **1. Algoritma & Struktur Data Mandiri** | **40%** | • Keberhasilan implementasi RBT / Hash Map murni tanpa STL map.<br>• Logika rotasi/balancing atau hashing/collision/rehashing berjalan presisi.<br>• Pointer & alokasi memori bersih (destruktor melepas seluruh node dengan `delete`). |
| **2. Fungsionalitas GUI & Integrasi Kamus** | **25%** | • UI desktop berjalan mulus dan stabil.<br>• Switch bahasa (ID ⇄ EN) bekerja presisi.<br>• Input kata secara tepat memicu terjemahan & gimmick yang relevan.<br>• Penanganan kata yang tidak terdaftar tidak menimbulkan crash. |
| **3. Kreativitas & Kesesuaian Tema** | **20%** | • Memiliki minimal **10 - 15 kata khusus** sesuai tema kelompok.<br>• Variasi Easter Egg unik (gambar, suara, animasi, interaksi, atau link eksternal).<br>• Penerapan Polimorfisme C++ pada class Easter Egg. |
| **4. Dokumentasi & Sesi Demo / QnA** | **15%** | • README memuat cara build dan daftar cheat sheet kata kunci gimmick.<br>• Setiap anggota kelompok mampu menjelaskan baris kode dan algoritma saat diuji asdos. |
| **Bonus (Opsional)** | **+10%** | Autocomplete kata saat mengetik, atau visualizer struktur data (grafik RBT/Hash bucket di UI). |


---
*Selamat Berkarya dan Sukses Menjalani Tugas Besar Struktur Data!*

---
---

# 🧠 IMPLEMENTASI KELOMPOK 1 — THE PROGRAMMER'S NIGHTMARE

> Bagian di bawah ini adalah dokumentasi hasil implementasi. Seluruh ketentuan
> tugas pada bagian atas README sengaja dipertahankan apa adanya.

## 1. Nama Aplikasi

**The Programmer's Nightmare — Kamus RBT** (`kamus_app`)

## 2. Deskripsi Proyek

Aplikasi desktop kamus dwibahasa **Indonesia ⇄ Inggris** untuk istilah
pemrograman, komputer, teknologi informasi, dan kehidupan mahasiswa IT.
Pengguna mengetik istilah, memilih arah terjemahan, lalu melihat terjemahan,
kategori, penjelasan singkat, dan Easter Egg yang melekat pada istilah tersebut.
Seluruh data disimpan di dalam **Red-Black Tree buatan sendiri** (bukan
`std::map` / `std::unordered_map` / `std::set`).

## 3. Tema Kelompok

- **Kelompok 1 — The Programmer's Nightmare**
- Struktur data utama: **Red-Black Tree**
- Visual: dark mode, terminal hijau ala Matrix, nuansa IDE/hacker.

## 4. Teknologi yang Digunakan

| Komponen | Keterangan |
|---|---|
| C++17 | Bahasa implementasi, standar sesuai template |
| Dear ImGui 1.93.2 WIP | GUI immediate-mode, sudah vendored di `libs/imgui` |
| SDL2 | Window, renderer, event loop, backend ImGui |
| CMake 3.16+ | Build cross-platform (target `kamus_app`, `kamus_tests`) |
| Makefile | Build alternatif `make`, `make run`, `make test`, `make clean` |
| Red-Black Tree | Implementasi manual dengan sentinel NIL |
| CSV | Data kamus terpisah di `data/dictionary.csv` |

Tidak ada dependency eksternal baru yang ditambahkan. `include/HashMap.hpp`
dipertahankan dari template tetapi tidak dipakai karena grup 1 berjalur RBT.

## 5. Struktur Folder

```
TUGAS-BESAR-STRUKDAT/
├── CMakeLists.txt            # Build CMake + target test CTest
├── Makefile                  # Build Make + target test
├── README.md                 # Ketentuan tugas + dokumentasi implementasi
├── assets/                   # Asset kosong dari template
├── data/
│   └── dictionary.csv        # 24 istilah, sumber data kamus
├── include/
│   ├── AppUI.hpp             # Deklarasi UI utama
│   ├── BSODEasterEgg.hpp
│   ├── Dictionary.hpp        # Kamus dua arah + dua RBT
│   ├── DictionaryData.hpp    # Parser data CSV
│   ├── EasterEgg.hpp         # Interface wajib dari template (tidak diubah)
│   ├── EggDrawUtil.hpp       # Helper gambar panel Easter Egg
│   ├── GlitchEasterEgg.hpp
│   ├── HashMap.hpp           # Template, tidak dipakai grup 1
│   ├── MatrixEasterEgg.hpp
│   ├── MemeEasterEgg.hpp
│   ├── RedBlackTree.hpp      # Node, rotasi, fix-up, validasi
│   ├── TerminalEasterEgg.hpp
│   ├── TextUtil.hpp          # Normalisasi teks
│   └── ThemeHelper.hpp       # Tema template (theme 1 disesuaikan tipografinya)
├── libs/
│   ├── imgui/                # ImGui + backend SDL2 dari template
│   └── stb_image.h
├── src/
│   ├── AppUI.cpp
│   ├── BSODEasterEgg.cpp
│   ├── Dictionary.cpp
│   ├── DictionaryData.cpp
│   ├── GlitchEasterEgg.cpp
│   ├── MatrixEasterEgg.cpp
│   ├── MemeEasterEgg.cpp
│   ├── RedBlackTree.cpp
│   ├── TerminalEasterEgg.cpp
│   ├── TextUtil.cpp
│   └── main.cpp              # Entry point SDL/ImGui dari template
└── tests/
    └── test_core.cpp         # Test RBT, Dictionary, polymorphism
```

## 6. Penjelasan Red-Black Tree

Implementasi ada di `include/RedBlackTree.hpp` dan `src/RedBlackTree.cpp`.

Setiap node memiliki:

```cpp
std::string key;          // sudah dinormalisasi (huruf kecil, trim)
std::string translation;
std::string description;
std::string category;
EasterEgg* gimmick;       // non-owning, dimiliki Dictionary
Color color;              // RED atau BLACK (enum)
Node* left;
Node* right;
Node* parent;
```

Lima properti RBT dipenuhi:

1. Setiap node berwarna `RED` atau `BLACK`.
2. Root selalu `BLACK`.
3. Sentinel `NIL` berwarna `BLACK`; semua daun menunjuk ke satu node `nil_`.
4. Node merah tidak memiliki anak merah.
5. Black-height dari sebuah node ke semua descendant `NIL` identik.

Fungsi `bool validate(std::string& reason) const` memeriksa:
root hitam, tidak ada red-red violation, black-height konsisten,
relasi BST benar (dengan batas eksklusif), dan konsistensi parent-child.
Fungsi ini dipanggil saat inisialisasi UI dan di test suite.

### Insert

`insert()` melakukan:

1. Normalisasi kunci (`TextUtil::normalizeKey`).
2. Tolak kunci kosong atau duplikat.
3. Buat node baru berwarna `RED`, anak-anaknya diarahkan ke `nil_`.
4. Lakukan BST insert biasa sambil menyimpan `parent`.
5. Panggil `insertFixUp()` lalu paksa root menjadi `BLACK`.

Karena node baru merah, properti black-height tidak berubah; yang mungkin
rusak hanya aturan merah-merah. Itu yang diperbaiki `insertFixUp()`.

### Search

`search()` menuruni tree dari root seperti BST biasa:
jika kunci lebih kecil ke kiri, lebih besar ke kanan, sama berarti ditemukan.
Kunci sudah dinormalisasi, sehingga pencarian **case-insensitive** dan
spasi berlebih otomatis ditangani. Kompleksitas `O(log n)`.

Template menyediakan signature lama:

```cpp
bool insert(const std::string& key, const std::string& translation,
            EasterEgg* gimmick = nullptr);
bool search(const std::string& key, std::string& outTranslation,
            EasterEgg*& outGimmick) const;
```

Signature tersebut tetap dipertahankan sebagai overload kompatibel. UI memakai
overload lengkap yang juga mengembalikan `description`, `category`, dan `gimmick`.

### Rotasi dan Balancing

`rotateLeft(x)` dan `rotateRight(y)` melakukan **seluruh** penyambungan ulang
pointer:

- `left`/`right` dari node terkait,
- `parent` dari anak yang dipindah,
- `parent` dari node yang diangkat,
- `root_` bila rotasi terjadi di akar.

`insertFixUp()` mengikuti tiga kasus CLRS:

1. **Paman merah** → recolor parent + paman jadi hitam, kakek merah, lanjut naik.
2. **Paman hitam, zig-zag** → rotasi pada parent untuk membentuk zig-zig.
3. **Paman hitam, zig-zig** → recolor parent/kakek lalu rotasi pada kakek.

Di akhir, root dipaksa hitam. Pengujian rotasi kiri/kanan dan recoloring
ada di `testRotationsAndRecoloring()`.

## 7. Sistem Kamus Dua Arah

`Dictionary` memakai **dua Red-Black Tree**:

- `indonesianToEnglish_`: key = bahasa Indonesia → translation = Inggris
- `englishToIndonesian_`: key = Inggris → translation = Indonesia

Kedua tree mendapat pointer `EasterEgg*` yang sama untuk satu entri.
`Dictionary` memilikinya lewat `std::vector<EggBinding>` dan menghapusnya
di destruktor; node di tree hanya menyimpan pointer non-owning.

Penanganan input:

- Huruf besar/kecil dianggap sama.
- Spasi di awal/akhir dibuang, spasi beruntun jadi satu.
- Input kosong/whitespace menghasilkan status `EMPTY INPUT`, bukan crash.
- Kata tidak ada menghasilkan status `NOT FOUND`, UI tetap stabil.
- Arah salah (misal mencari `memory leak` pada tree Indonesia) tidak ditemukan.

Data dibaca dari `data/dictionary.csv` memakai `std::ifstream`. Format:

```
id|indonesia|english|kategori|deskripsi|egg
```

Parser manual memakai `find()`/`substr()` (tanpa `stringstream`).
`main.cpp` mencari file dari folder executable, folder kerja saat ini, dan
folder induk, sehingga aplikasi tetap menemukan data baik dijalankan dari
`build/`, `bin/`, maupun root repository.

## 8. Easter Egg dan Polymorphism

Interface dari template tetap dipakai tanpa perubahan:

```cpp
class EasterEgg {
public:
    virtual ~EasterEgg() = default;
    virtual void renderUI(SDL_Renderer* renderer) = 0;
};
```

Lima turunan konkret:

| Kelas | File | Efek |
|---|---|---|
| `BSODEasterEgg` | `include/BSODEasterEgg.hpp`, `src/BSODEasterEgg.cpp` | Fake BSOD biru + kode STOP + teks berkedip |
| `MatrixEasterEgg` | `include/MatrixEasterEgg.hpp`, `src/MatrixEasterEgg.cpp` | Hujan karakter `0`, `1`, `X` hijau |
| `MemeEasterEgg` | `include/MemeEasterEgg.hpp`, `src/MemeEasterEgg.cpp` | Meme "IT WORKS ON MY MACHINE" + ASCII cow |
| `GlitchEasterEgg` | `include/GlitchEasterEgg.hpp`, `src/GlitchEasterEgg.cpp` | Baris warna acak deterministik + teks RGB terpisah |
| `TerminalEasterEgg` | `include/TerminalEasterEgg.hpp`, `src/TerminalEasterEgg.cpp` | Terminal hacker dengan efek mengetik |

Semua efek digambar memakai `ImDrawList` pada frame ImGui yang sama,
sehingga ringan dan ikut dirender ke `SDL_Renderer` oleh backend template.
Tidak ada `sleep`, thread, atau animasi blocking.

`Dictionary::eggForKind()` membuat satu instance per jenis gimmick dan
menaruhnya di kedua tree. Pemanggilan di UI selalu melalui `EasterEgg*`,
jadi `renderUI()` didispatch secara virtual. Test suite membuktikan hal ini
dengan subclass `CountingEgg` dan `dynamic_cast` pada hasil lookup.

## 9. GUI dan Integrasi Backend

`AppUI` menggantikan placeholder di `src/main.cpp` dengan:

- **Header**: nama aplikasi, identitas grup, ukuran window.
- **Search section**: input, tombol `SEARCH`, `CLEAR`, radio `ID -> EN` /
  `EN -> ID`, indikator arah, autocomplete 6 saran, riwayat 8 pencarian.
- **Result section**: query, terjemahan, kategori, deskripsi, area Easter Egg.
- **Status section**: pesan ditemukan/tidak ditemukan/kosong + status validasi RBT.
- **Bonus**: tombol `SHOW RED-BLACK TREE` menampilkan visualizer node merah/hitam.
- Backdrop Matrix berupa teks redup beranimasi ringan.

Setiap widget terhubung ke `Dictionary`: tidak ada tombol dekoratif.
`ThemeHelper::applyProgrammerTheme()` dipanggil dari `main.cpp`; warna teks
theme 1 sedikit diterangkan supaya nyaman dibaca.

## 10. Cara Instalasi Dependency

Ikuti prasyarat pada bagian atas README:

```bash
# Linux (Ubuntu/Debian)
sudo apt update && sudo apt install g++ make cmake libsdl2-dev

# macOS
brew install sdl2 cmake make

# Windows (MSYS2 UCRT64, disarankan)
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2 \
        mingw-w64-ucrt-x86_64-cmake make
```

ImGui sudah termasuk di repository, jadi tidak perlu diinstall terpisah.

## 11. Cara Build

### CMake (disarankan)

```bash
cmake -S . -B build
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

Pada MSYS2 Windows dengan toolchain UCRT64:

```bash
cmake -S . -B build -G "MinGW Makefiles" \
  -DCMAKE_CXX_COMPILER=/ucrt64/bin/g++.exe \
  -DCMAKE_MAKE_PROGRAM=/mingw64/bin/mingw32-make.exe
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

### Makefile

```bash
make            # atau mingw32-make pada MSYS2 Windows
make test
make clean
```

Makefile otomatis mencoba `pkg-config`, lalu `sdl2-config`, dan menyalin
`data/` ke `bin/` setelah build. `libdl` hanya dipakai di Linux.

## 12. Cara Menjalankan Aplikasi

```bash
# CMake build dir
./build/kamus_app        # Linux/macOS
./build/kamus_app.exe    # Windows

# Makefile
make run                 # menjalankan ./bin/kamus_app
```

Ketik istilah, pilih arah, lalu klik `SEARCH` atau tekan Enter.
Klik saran autocomplete atau entri riwayat untuk mengulang pencarian.

## 13. Daftar Istilah Kamus (24 entri)

| No | Indonesia | English | Kategori |
|---:|---|---|---|
| 1 | kesalahan segmen | segmentation fault | Memori |
| 2 | kebocoran memori | memory leak | Memori |
| 3 | konflik penggabungan | merge conflict | Kontrol Versi |
| 4 | perulangan tak hingga | infinite loop | Kontrol Alur |
| 5 | kode spageti | spaghetti code | Kualitas Kode |
| 6 | penelusuran bug | debugging | Kualitas Kode |
| 7 | kompilator | compiler | Toolchain |
| 8 | waktu jalan | runtime | Toolchain |
| 9 | produksi | production | Deployment |
| 10 | penerapan | deployment | Deployment |
| 11 | basis data | database | Data |
| 12 | rekursi | recursion | Algoritma |
| 13 | penunjuk | pointer | Memori |
| 14 | pengumpulan sampah | garbage collection | Memori |
| 15 | luapan tumpukan | stack overflow | Memori |
| 16 | kontrol versi | version control | Kontrol Versi |
| 17 | algoritma | algorithm | Algoritma |
| 18 | kutu perangkat lunak | software bug | Kualitas Kode |
| 19 | komit | commit | Kontrol Versi |
| 20 | host lokal | localhost | Jaringan |
| 21 | kesalahan sintaks | syntax error | Toolchain |
| 22 | kerangka kerja | framework | Arsitektur |
| 23 | cadangan | backup | Data |
| 24 | lebar pita | bandwidth | Jaringan |

Deskripsi lengkap ada di `data/dictionary.csv`; file ini bisa ditambah
tanpa mengubah kode C++.

## 14. Daftar Easter Egg dan Pemicunya

| Gimmick | Pemicu (cari salah satu kata kunci) |
|---|---|
| BSOD | `segmentation fault`, `production`, `stack overflow`, `syntax error` |
| Matrix | `database`, `recursion`, `garbage collection`, `algorithm`, `framework` |
| Meme | `merge conflict`, `spaghetti code`, `software bug` |
| Glitch | `infinite loop`, `runtime`, `pointer`, `localhost`, `bandwidth` |
| Terminal | `memory leak`, `debugging`, `compiler`, `deployment`, `version control`, `commit`, `backup` |

Cari dalam bahasa mana pun: karena kedua tree memakai instance gimmick yang
sama, `segmentation fault` (EN→ID) dan `kesalahan segmen` (ID→EN) memicu BSOD.

## 15. Pembagian Modul Program

| Modul | Tanggung jawab |
|---|---|
| `TextUtil.*` | Trim, lowercase ASCII, normalisasi spasi, prefix check |
| `RedBlackTree.*` | Node, sentinel NIL, insert, search, rotasi, fix-up, validasi, traversal, snapshot |
| `DictionaryData.*` | Parser CSV dan struktur `Term` |
| `Dictionary.*` | Dua RBT, arah terjemahan, lookup, autocomplete, kepemilikan Easter Egg |
| `EasterEgg.hpp` | Interface polymorphism dari template |
| `*EasterEgg.*` | Lima implementasi efek visual |
| `EggDrawUtil.hpp` | Helper panel dan teks ImDrawList |
| `AppUI.*` | Layout, event UI, status, riwayat, visualizer |
| `main.cpp` | SDL/ImGui lifecycle, pencarian path data, theme |
| `tests/test_core.cpp` | Pengujian otomatis core |
| `CMakeLists.txt` / `Makefile` | Build dan test target |

## 16. Pengujian yang Sudah Dijalankan

- `ctest --test-dir build --output-on-failure` → **1/1 test passed**.
- `make test` → **ALL CORE TESTS PASSED**.
- Build CMake dan Makefile → **berhasil tanpa error kompilasi**.
- Smoke test GUI → window terbuka, tetap hidup sampai dihentikan, tidak ada
  stderr error; perbandingan screenshot sebelum/sesudah menunjukkan UI benar-benar
  dirender.
- Test core mencakup: insert tunggal, duplikat, 160 insert berurutan,
  160 insert terbalik, search ada/tidak ada/kapital/spasi, rotasi kiri,
  rotasi kanan, recoloring, validasi kelima properti, dua arah kamus,
  input kosong, kata tidak ditemukan, autocomplete, dan virtual dispatch
  Easter Egg.

Yang **belum** diotomatisasi: klik mouse/keyboard GUI melalui script.
Interaksi UI diverifikasi lewat integrasi fungsi di `AppUI` dan smoke test,
bukan melalui automation framework.

## 17. Kepatuhan Batasan STL

Struktur kamus **tidak** memakai `std::map`, `std::unordered_map`,
`std::set`, atau `std::multimap`. STL yang dipakai hanya:
`std::string`, `std::vector` (autocomplete, riwayat, snapshot, parser),
`std::ifstream`, dan `std::cout`/`std::cerr`. Semua pointer node dikelola
manual dengan destruktor post-order; Easter Egg dihapus sekali oleh `Dictionary`.

## 18. Fitur Bonus

- **Autocomplete**: saran key dari traversal inorder RBT, case-insensitive.
- **Red-Black Tree Visualizer**: tombol tampil/sembunyi; node merah vs hitam,
  garis parent-child, sumbu x = posisi inorder.

Keduanya tidak mengubah struktur data utama dan bisa dimatikan/diabaikan
tanpa mengganggu pencarian.

## 19. Perintah Ringkas

```bash
# Build + test (CMake)
cmake -S . -B build && cmake --build build -j4 && \
  ctest --test-dir build --output-on-failure

# Jalankan (CMake)
./build/kamus_app.exe

# Build + test + jalankan (Makefile / MSYS2)
mingw32-make && mingw32-make test && mingw32-make run

# Bersihkan
mingw32-make clean
```

