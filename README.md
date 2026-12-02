# The Programmer's Nightmare — Kamus RBT (Strukdat B1)

Aplikasi desktop **Kamus Dwibahasa Indonesia ⇄ Inggris** bertema **The Programmer's Nightmare** yang dibangun menggunakan **C++17**, **SDL2**, dan **Dear ImGui**, dengan struktur data utama **Red-Black Tree (RBT)** yang diimplementasikan dari nol (*from scratch*).

---

## Fitur Utama

1. **Halaman Depan (Splash Screen)**
   - Halaman pembuka sebelum masuk ke menu kamus, berisi judul **The Programmer's Nightmare** dan daftar 5 anggota kelompok dengan palet **merah, hitam, dan putih**:
     1. Ghithrif Asyraf (`11251008`)
     2. Abdul Mutalif (`11251038`)
     3. Kenzo Faeyza Xavier (`11251058`)
     4. Dzaky Icksan Kastara (`11251070`)
     5. Edwin Kurniawan Eka Julianda (`11251082`)
   - Masuk ke kamus dengan tombol **Masuk ke Kamus**, atau menekan **`ENTER`** / **`SPASI`**. `Esc` untuk keluar aplikasi.
   - Tombol **Background** (pojok kanan atas) untuk mengganti latar; background pada halaman depan sengaja diredupkan (atur lewat konstanta `kSplashDim` di `AppUI::drawSplash()`).
   - Ukuran teks menyesuaikan ukuran jendela. Dari menu kamus, tombol **`<  Kembali`** di header membawa pengguna kembali ke halaman depan.

2. **Kamus Dwibahasa Berbasis Red-Black Tree (`O(log n)`)**
   - Mendukung pencarian dua arah: **Indonesia → Inggris (`ID -> EN`)** dan **Inggris → Indonesia (`EN -> ID`)**.
   - **Deteksi bahasa otomatis**: penanda `ID -> EN` / `EN -> ID` di panel pencarian hanya sebagai indikator (bukan tombol). Arah ditentukan dari kata yang diketik (kecocokan persis, lalu awalan kata); jika ambigu, arah sebelumnya dipertahankan.
   - Menggunakan dua pohon Red-Black Tree terpisah (`RedBlackTree` di `include/RedBlackTree.hpp` & `src/RedBlackTree.cpp`) dengan operasi insert, rotasi kiri/kanan, recoloring, dan validasi 5 properti RBT.
   - Dilengkapi **Autocomplete** saran istilah, **History** pencarian (tanpa duplikat, terbaru di atas), dan contoh istilah cepat pada panel hasil sebelum pencarian pertama.

3. **Visualizer Red-Black Tree Interaktif**
   - Menampilkan struktur node **RED** (crimson) dan **BLACK** (obsidian) beserta garis penghubung parent–child secara langsung di panel hasil.
   - Node yang cocok dengan hasil pencarian ditandai dengan *highlight* bingkai emas, lengkap dengan *horizontal scrollbar*.

4. **Tampilan Red-Black & Custom Background**
   - Tema antarmuka **Obsidian Black & Crimson Red** (`ThemeHelper::applyRedBlackTheme()`) dengan tipografi TTF yang jelas dan tata letak lega.
   - **Custom Background**: Mendukung gambar bawaan (`assets/bg.jpg`), mode polos (`Solid Obsidian`), serta pemuatan gambar kustom (`.png`, `.jpg`, `.jpeg`, `.bmp`) dari folder khusus `assets/backgrounds/` melalui tombol **Background** di **halaman depan**, lengkap dengan pengatur tingkat kegelapan overlay.

5. **Gimmick Interaktif & Mini-Game Rahasia ("Program dalam Program")**
   - **Gimmick Layar Penuh** (`include/SearchGimmick.hpp`):
     - `bug` — *Bug Swarm*: serangga merayap di layar dan bisa diklik untuk dipencet.
     - `cookie` — *Cookie Overload*: hujan kukis aneka rasa yang bisa diklik 5 kali hingga habis.
     - `firewall` — *Fullscreen Firewall*: efek kobaran api di seluruh layar.
     - `phishing` — *Phishing Hooks*: kail digital turun dari atas layar.
     - `spam` — *Adware Flood*: banjir banner spam pop-up.
   - **Mini-Game Rahasia: Debug Invaders** (`include/DebugInvaders.hpp`):
     - Dipicu dengan mengetik **`debug invaders`**, **`invaders`**, **`shooter`**, atau **`game`** di kolom pencarian.
     - Kontrol: `A` / `D` atau `Panah Kiri` / `Panah Kanan` untuk bergerak, `Space` / `W` / `Panah Atas` / `Klik Kiri` untuk menembak, `R` untuk restart, dan `Esc` untuk keluar.
   - **Kelas `EasterEgg` Polimorfik** (`include/EasterEgg.hpp`): `BSODEasterEgg`, `MatrixEasterEgg`, `MemeEasterEgg`, `GlitchEasterEgg`, dan `TerminalEasterEgg`.

---

## Struktur Proyek

```text
Strukdat-kel-1/
├── assets/
│   ├── bg.jpg                  # Background default aplikasi
│   └── backgrounds/            # Folder khusus custom background (.png/.jpg/.jpeg/.bmp)
├── data/
│   └── dictionary.csv          # Dataset istilah kamus (id|indonesia|english|kategori|deskripsi|egg)
├── include/
│   ├── AppUI.hpp               # Antarmuka utama Dear ImGui + halaman depan + background picker
│   ├── DebugInvaders.hpp       # Mini-game rahasia Debug Invaders
│   ├── Dictionary.hpp          # Mesin kamus dua arah berbasis dua Red-Black Tree
│   ├── DictionaryData.hpp      # Loader & parser data/dictionary.csv
│   ├── HashMap.hpp             # Skeleton template Hash Map (tidak dipakai di aplikasi ini)
│   ├── RedBlackTree.hpp        # Implementasi struktur data Red-Black Tree
│   ├── SearchGimmick.hpp       # Manajer gimmick layar penuh (bug, cookie, firewall, dll.)
│   ├── ThemeHelper.hpp         # Preset tema warna (applyRedBlackTheme, dll.)
│   ├── TextUtil.hpp            # Utilitas normalisasi & trim string
│   ├── EasterEgg.hpp           # Base class polimorfik Easter Egg
│   ├── BSODEasterEgg.hpp
│   ├── MatrixEasterEgg.hpp
│   ├── MemeEasterEgg.hpp
│   ├── GlitchEasterEgg.hpp
│   ├── TerminalEasterEgg.hpp
│   └── EggDrawUtil.hpp
├── src/
│   ├── main.cpp                # Entry point SDL2 + Dear ImGui + setup font
│   ├── AppUI.cpp               # Halaman depan, deteksi bahasa, panel pencarian & hasil
│   ├── Dictionary.cpp
│   ├── DictionaryData.cpp
│   ├── RedBlackTree.cpp
│   ├── TextUtil.cpp
│   └── *EasterEgg.cpp
├── tests/
│   └── test_core.cpp           # Unit test RBT, TextUtil, Dictionary, dan Easter Egg
├── libs/
│   ├── imgui/                  # Dear ImGui + backend SDL2 & SDLRenderer2
│   └── stb_image.h             # Loader gambar untuk background
├── Makefile
└── CMakeLists.txt
```

---

## Cara Build & Menjalankan

### Prasyarat
- Compiler C++17 (`g++` atau `clang++`)
- Library **SDL2** (`libsdl2-dev` di Ubuntu/Debian atau `sdl2` di Arch/macOS/MSYS2)

### Menggunakan `make`
```bash
# Build aplikasi utama (bin/kamus_app)
make

# Build dan langsung jalankan aplikasi
make run

# Build dan jalankan unit test (bin/kamus_tests)
make test

# Bersihkan file hasil build
make clean
```

### Menggunakan `CMake`
```bash
cmake -S . -B build
cmake --build build
./build/kamus_app
```

---

## Format Dataset (`data/dictionary.csv`)

Setiap baris non-komentar menggunakan pemisah `|` dengan format:
```text
id|indonesia|english|kategori|deskripsi|egg
```
Nilai `egg` yang didukung: `BSOD`, `MATRIX`, `MEME`, `GLITCH`, `TERMINAL`, atau `NONE`.
