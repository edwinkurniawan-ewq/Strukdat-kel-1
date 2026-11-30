#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "EasterEgg.hpp"
#include "RedBlackTree.hpp"

// Arah terjemahan yang dipilih pengguna di UI.
enum class Direction {
    IndonesianToEnglish,
    EnglishToIndonesian
};

// Hasil pencarian siap ditampilkan UI; tidak mengandung pointer node mentah.
struct LookupResult {
    bool found = false;
    std::string query;
    std::string translation;
    std::string description;
    std::string category;
    EasterEgg* gimmick = nullptr;  // non-owning, dimiliki Dictionary
    std::string message;
};

/**
 * Sistem kamus dwibahasa.
 * Dua Red-Black Tree dipakai: satu untuk ID->EN dan satu untuk EN->ID.
 * Kedua tree memakai instance EasterEgg yang sama (polymorphism lewat base pointer).
 */
class Dictionary {
public:
    Dictionary();
    ~Dictionary();

    Dictionary(const Dictionary&) = delete;
    Dictionary& operator=(const Dictionary&) = delete;

    // Memuat data dari CSV, membuat Easter Egg, lalu mengisi kedua tree.
    bool load(const std::string& path, std::string& message);

    std::size_t size() const;
    LookupResult lookup(const std::string& query, Direction direction) const;

    // Autocomplete: saran key yang diawali prefix, sudah terurut dari RBT.
    std::vector<std::string> suggestions(const std::string& prefix,
                                         Direction direction,
                                         std::size_t maxCount) const;

    // Snapshot node untuk visualizer (bonus), diambil dari tree aktif.
    std::vector<NodeView> treeNodes(Direction direction) const;

    // Validasi kedua tree sekaligus (dipakai test internal).
    bool validate(std::string& reason) const;

private:
    struct EggBinding {
        std::string kind;
        EasterEgg* egg = nullptr;  // nullptr untuk "NONE"
    };

    // Dideklarasikan lebih dulu agar kedua tree dihancurkan lebih dulu.
    // Pointer gimmick di dalam node tidak boleh dipakai setelah egg dihapus.
    std::vector<EggBinding> eggs_;
    RedBlackTree indonesianToEnglish_;
    RedBlackTree englishToIndonesian_;

    EasterEgg* eggForKind(const std::string& kind);
    void clearEggs();
};
