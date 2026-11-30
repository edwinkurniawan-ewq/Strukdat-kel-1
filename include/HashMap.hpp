#pragma once

#include <string>
#include "EasterEgg.hpp"

/**
 * ============================================================================
 * SKELETON CUSTOM HASH MAP (UNTUK KELOMPOK JALUR HASH MAP)
 * ============================================================================
 * Mahasiswa WAJIB mengimplementasikan seluruh mekanisme Hash Table dari nol:
 * 1. Struct/Class HashNode (key, translation, pointer EasterEgg, next pointer)
 * 2. Fungsi Hash Mandiri (algoritma buatan sendiri, misal djb2, FNV, polynomial)
 * 3. Penanganan Tabrakan / Collision Handling (Separate Chaining atau Open Addressing)
 * 4. Dynamic Rehashing saat tabel mulai penuh (Load Factor > 0.75)
 * 5. Destruktor untuk menghapus alokasi array tabel dan rantai linked list
 *
 * DILARANG MENGGUNAKAN std::unordered_map DARI STL!
 */
class CustomHashMap {
private:
    // TODO: Definisikan array bucket dinamis, kapasitas, dan jumlah elemen di sini

public:
    CustomHashMap() {
        // TODO: Alokasikan tabel hash dengan kapasitas awal tertentu
    }

    ~CustomHashMap() {
        // TODO: Dealokasikan seluruh elemen dan memori array tabel (delete)
    }

    // TODO: Sisipkan kata, terjemahan, dan pointer gimmick ke dalam Hash Map
    void insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr) {
        // [TUGAS MAHASISWA]: Implementasikan hashing, collision handling, & dynamic rehashing
        (void)key; (void)translation; (void)gimmick;
    }

    // TODO: Cari kata pada Hash Map berdasarkan hash index
    bool search(const std::string& key, std::string& outTranslation, EasterEgg*& outGimmick) {
        // [TUGAS MAHASISWA]: Implementasikan pencarian O(1) average
        (void)key; (void)outTranslation; (void)outGimmick;
        return false;
    }
};
