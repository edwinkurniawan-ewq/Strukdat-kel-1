#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "EasterEgg.hpp"

/**
 * Ringkasan satu entri yang disimpan di dalam tree.
 * Dipakai supaya Dictionary bisa mengambil description/category/gimmick
 * tanpa mengakses struktur internal node secara langsung.
 */
struct TreeRecord {
    std::string key;
    std::string translation;
    std::string description;
    std::string category;
    EasterEgg* gimmick = nullptr;
};

/**
 * Snapshot node untuk visualizer UI dan pengujian struktur.
 * Menyimpan hubungan antar-node tanpa membocorkan pointer internal.
 */
struct NodeView {
    std::string key;
    bool red = false;
    std::string parentKey;
    std::string leftKey;
    std::string rightKey;
    int depth = 0;
};

/**
 * ============================================================================
 * RED-BLACK TREE BUATAN SENDIRI (TANPA std::map / std::set)
 * ============================================================================
 * Implementasi memakai sentinel NIL hitam. Setiap daun adalah pointer ke
 * nil_, bukan nullptr, sehingga penanganan rotasi dan fix-up konsisten.
 *
 * Properti yang dijaga:
 *  1. Tiap node berwarna RED atau BLACK.
 *  2. Root selalu BLACK.
 *  3. Semua NIL dianggap BLACK.
 *  4. Anak dari node RED pasti BLACK (tidak ada red-red violation).
 *  5. Black-height dari tiap node ke semua NIL descendant sama.
 */
class RedBlackTree {
public:
    enum Color { RED, BLACK };

    struct Node {
        std::string key;
        std::string translation;
        std::string description;
        std::string category;
        EasterEgg* gimmick = nullptr;  // non-owning; dimiliki Dictionary
        Color color = RED;
        Node* left = nullptr;
        Node* right = nullptr;
        Node* parent = nullptr;
    };

    RedBlackTree();
    ~RedBlackTree();

    // Tree memiliki node secara eksklusif. Hindari double-free.
    RedBlackTree(const RedBlackTree&) = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;

    // Signature kompatibel dengan skeleton template repository.
    bool insert(const std::string& key,
                const std::string& translation,
                EasterEgg* gimmick = nullptr);

    // Versi lengkap: key, translation, description, category, dan gimmick.
    bool insert(const TreeRecord& record);

    // Kosongkan tree (dipakai saat data kamus dimuat ulang).
    void clear();

    // Signature kompatibel dengan skeleton template repository.
    bool search(const std::string& key,
                std::string& outTranslation,
                EasterEgg*& outGimmick) const;

    // Versi lengkap untuk UI/kamus.
    bool search(const std::string& key, TreeRecord& out) const;

    // Dipakai pengujian dan visualizer.
    const Node* findNode(const std::string& key) const;
    bool validate(std::string& reason) const;
    std::size_t size() const;
    int height() const;
    std::vector<std::string> inorderKeys() const;
    std::vector<NodeView> dumpNodes() const;

private:
    Node* root_;
    Node* nil_;
    std::size_t size_;

    // --- operasi internal ---
    void rotateLeft(Node* x);
    void rotateRight(Node* y);
    void insertFixUp(Node* z);
    void transplant(Node* oldNode, Node* newNode);
    Node* searchNode(const std::string& normalizedKey) const;
    void destroy(Node* node);

    // --- pembantu validasi ---
    struct ValidationState {
        bool ok = true;
        std::string reason;
    };

    ValidationState checkNode(const Node* node,
                              const std::string& lowerBound,
                              const std::string& upperBound,
                              bool hasLower,
                              bool hasUpper,
                              int depth,
                              int& blackHeight) const;

    void collectNodes(const Node* node,
                      const Node* parent,
                      int depth,
                      std::vector<NodeView>& out) const;

    void collectKeys(const Node* node, std::vector<std::string>& out) const;
    int heightOf(const Node* node) const;
};
