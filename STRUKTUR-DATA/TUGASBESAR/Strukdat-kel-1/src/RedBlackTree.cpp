#include "RedBlackTree.hpp"

#include "TextUtil.hpp"

#include <algorithm>
#include <utility>

RedBlackTree::RedBlackTree() : root_(nullptr), nil_(nullptr), size_(0) {
    // Sentinel NIL: satu node hitam yang dipakai semua daun.
    // Memakai sentinel menghindari cabang `nullptr` di rotasi dan fix-up.
    nil_ = new Node();
    nil_->key.clear();
    nil_->color = BLACK;
    nil_->left = nil_;
    nil_->right = nil_;
    nil_->parent = nil_;

    root_ = nil_;
}

RedBlackTree::~RedBlackTree() {
    destroy(root_);
    delete nil_;
    nil_ = nullptr;
    root_ = nullptr;
    size_ = 0;
}

void RedBlackTree::destroy(Node* node) {
    if (node == nullptr || node == nil_) {
        return;
    }
    // Post-order: anak dilepas lebih dulu, baru node itu sendiri.
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool RedBlackTree::insert(const std::string& key,
                          const std::string& translation,
                          EasterEgg* gimmick) {
    TreeRecord record;
    record.key = key;
    record.translation = translation;
    record.gimmick = gimmick;
    return insert(record);
}

bool RedBlackTree::insert(const TreeRecord& record) {
    const std::string key = TextUtil::normalizeKey(record.key);
    if (key.empty()) {
        return false;  // kunci kosong ditolak, aplikasi tidak crash
    }

    if (searchNode(key) != nullptr) {
        return false;  // duplikat tidak dimasukkan (tree tetap valid)
    }

    Node* z = new Node();
    z->key = key;
    z->translation = record.translation;
    z->description = record.description;
    z->category = record.category;
    z->gimmick = record.gimmick;
    z->color = RED;  // node baru selalu merah
    z->left = nil_;
    z->right = nil_;
    z->parent = nil_;

    // --- BST insert biasa ---
    Node* y = nil_;
    Node* x = root_;
    while (x != nil_) {
        y = x;
        if (z->key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    z->parent = y;
    if (y == nil_) {
        root_ = z;
    } else if (z->key < y->key) {
        y->left = z;
    } else {
        y->right = z;
    }

    ++size_;
    insertFixUp(z);
    return true;
}

void RedBlackTree::clear() {
    destroy(root_);
    root_ = nil_;
    size_ = 0;
}

void RedBlackTree::insertFixUp(Node* z) {
    // Kasus utama: parent merah melanggar properti 4.
    // Perlakuan berubah tergantung apakah parent adalah anak kiri/kanan kakek.
    while (z->parent->color == RED) {
        Node* grandparent = z->parent->parent;

        if (z->parent == grandparent->left) {
            Node* uncle = grandparent->right;

            // Kasus 1: paman merah -> recolor, naikkan z ke kakek.
            if (uncle->color == RED) {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            } else {
                // Kasus 2: paman hitam dan z anak kanan -> rotasi kiri parent.
                if (z == z->parent->right) {
                    z = z->parent;
                    rotateLeft(z);
                }
                // Kasus 3: recolor + rotasi kanan kakek.
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(z->parent->parent);
            }
        } else {
            // Simetris: parent adalah anak kanan kakek.
            Node* uncle = grandparent->left;

            if (uncle->color == RED) {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rotateRight(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateLeft(z->parent->parent);
            }
        }
    }

    root_->color = BLACK;  // properti 2: root hitam
}

void RedBlackTree::rotateLeft(Node* x) {
    Node* y = x->right;
    if (y == nil_) {
        return;  // tidak ada anak kanan yang bisa diangkat
    }

    // Pindahkan subtree kiri y menjadi subtree kanan x.
    x->right = y->left;
    if (y->left != nil_) {
        y->left->parent = x;
    }

    // Sambungkan y ke tempat x dulu.
    y->parent = x->parent;
    if (x->parent == nil_) {
        root_ = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    // Pasang x sebagai anak kiri y.
    y->left = x;
    x->parent = y;
}

void RedBlackTree::rotateRight(Node* y) {
    Node* x = y->left;
    if (x == nil_) {
        return;  // tidak ada anak kiri yang bisa diangkat
    }

    y->left = x->right;
    if (x->right != nil_) {
        x->right->parent = y;
    }

    x->parent = y->parent;
    if (y->parent == nil_) {
        root_ = x;
    } else if (y == y->parent->right) {
        y->parent->right = x;
    } else {
        y->parent->left = x;
    }

    x->right = y;
    y->parent = x;
}

void RedBlackTree::transplant(Node* oldNode, Node* newNode) {
    // Helper penyesuaian parent bila suatu subtree diganti (dipakai saat
    // pengujian/ekspansi delete; insert-fixup sendiri memakai rotasi penuh).
    if (oldNode->parent == nil_) {
        root_ = newNode;
    } else if (oldNode == oldNode->parent->left) {
        oldNode->parent->left = newNode;
    } else {
        oldNode->parent->right = newNode;
    }
    newNode->parent = oldNode->parent;
}

RedBlackTree::Node* RedBlackTree::searchNode(
    const std::string& normalizedKey) const {
    Node* current = root_;
    while (current != nil_) {
        if (normalizedKey == current->key) {
            return current;
        }
        if (normalizedKey < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;
}

bool RedBlackTree::search(const std::string& key,
                          std::string& outTranslation,
                          EasterEgg*& outGimmick) const {
    TreeRecord record;
    if (!search(key, record)) {
        return false;
    }
    outTranslation = record.translation;
    outGimmick = record.gimmick;
    return true;
}

bool RedBlackTree::search(const std::string& key, TreeRecord& out) const {
    const std::string normalizedKey = TextUtil::normalizeKey(key);
    Node* found = searchNode(normalizedKey);
    if (found == nullptr) {
        return false;
    }

    out.key = found->key;
    out.translation = found->translation;
    out.description = found->description;
    out.category = found->category;
    out.gimmick = found->gimmick;
    return true;
}

const RedBlackTree::Node* RedBlackTree::findNode(
    const std::string& key) const {
    return searchNode(TextUtil::normalizeKey(key));
}

std::size_t RedBlackTree::size() const {
    return size_;
}

int RedBlackTree::height() const {
    if (root_ == nil_) {
        return 0;
    }
    const int leftHeight = (root_->left == nil_) ? 0 : heightOf(root_->left);
    const int rightHeight = (root_->right == nil_) ? 0 : heightOf(root_->right);
    return 1 + std::max(leftHeight, rightHeight);
}

int RedBlackTree::heightOf(const Node* node) const {
    if (node == nullptr || node == nil_) {
        return 0;
    }
    return 1 + std::max(heightOf(node->left), heightOf(node->right));
}

void RedBlackTree::collectKeys(const Node* node,
                               std::vector<std::string>& out) const {
    if (node == nullptr || node == nil_) {
        return;
    }
    collectKeys(node->left, out);
    out.push_back(node->key);
    collectKeys(node->right, out);
}

std::vector<std::string> RedBlackTree::inorderKeys() const {
    std::vector<std::string> result;
    result.reserve(size_);
    collectKeys(root_, result);
    return result;
}

void RedBlackTree::collectNodes(const Node* node,
                                const Node* parent,
                                int depth,
                                std::vector<NodeView>& out) const {
    if (node == nullptr || node == nil_) {
        return;
    }

    NodeView view;
    view.key = node->key;
    view.red = (node->color == RED);
    view.depth = depth;
    view.parentKey = (parent != nullptr && parent != nil_) ? parent->key : "";
    view.leftKey = (node->left != nil_) ? node->left->key : "";
    view.rightKey = (node->right != nil_) ? node->right->key : "";
    out.push_back(view);

    collectNodes(node->left, node, depth + 1, out);
    collectNodes(node->right, node, depth + 1, out);
}

std::vector<NodeView> RedBlackTree::dumpNodes() const {
    std::vector<NodeView> result;
    result.reserve(size_);
    collectNodes(root_, nullptr, 0, result);
    return result;
}

RedBlackTree::ValidationState RedBlackTree::checkNode(
    const Node* node,
    const std::string& lowerBound,
    const std::string& upperBound,
    bool hasLower,
    bool hasUpper,
    int depth,
    int& blackHeight) const {
    ValidationState state;

    if (node == nullptr) {
        state.ok = false;
        state.reason = "null child pointer outside NIL sentinel";
        return state;
    }

    // Properti 3: NIL adalah hitam dan mengakhiri jalur dengan black-height 1.
    if (node == nil_) {
        blackHeight = 1;
        return state;
    }

    if (depth > static_cast<int>(size_) + 2) {
        state.ok = false;
        state.reason = "tree depth exceeds node count (possible cycle)";
        return state;
    }

    // Properti 1: warna hanya RED/BLACK (enum menjamin, tapi tetap dicek).
    if (node->color != RED && node->color != BLACK) {
        state.ok = false;
        state.reason = "node has invalid color";
        return state;
    }

    // Properti 4: node merah tidak boleh punya anak merah.
    if (node->color == RED) {
        if (node->left->color == RED || node->right->color == RED) {
            state.ok = false;
            state.reason = "red-red violation at key: " + node->key;
            return state;
        }
    }

    // Konsistensi parent-child.
    if (node == root_) {
        if (node->parent != nil_) {
            state.ok = false;
            state.reason = "root parent is not NIL";
            return state;
        }
    } else if (node->parent == nullptr || node->parent == nil_) {
        state.ok = false;
        state.reason = "non-root node has invalid parent: " + node->key;
        return state;
    }

    if (node->left != nil_ && node->left->parent != node) {
        state.ok = false;
        state.reason = "left child parent mismatch at key: " + node->key;
        return state;
    }
    if (node->right != nil_ && node->right->parent != node) {
        state.ok = false;
        state.reason = "right child parent mismatch at key: " + node->key;
        return state;
    }

    // Relasi BST dengan batas eksklusif (duplikat tidak diperbolehkan).
    if (hasLower && !(lowerBound < node->key)) {
        state.ok = false;
        state.reason = "BST lower bound violated at key: " + node->key;
        return state;
    }
    if (hasUpper && !(node->key < upperBound)) {
        state.ok = false;
        state.reason = "BST upper bound violated at key: " + node->key;
        return state;
    }

    int leftBlackHeight = 0;
    int rightBlackHeight = 0;

    state = checkNode(node->left, lowerBound, node->key, hasLower, true,
                      depth + 1, leftBlackHeight);
    if (!state.ok) {
        return state;
    }

    state = checkNode(node->right, node->key, upperBound, true, hasUpper,
                      depth + 1, rightBlackHeight);
    if (!state.ok) {
        return state;
    }

    // Properti 5: black-height kiri dan kanan harus identik.
    if (leftBlackHeight != rightBlackHeight) {
        state.ok = false;
        state.reason = "black-height mismatch at key: " + node->key;
        return state;
    }

    blackHeight = leftBlackHeight + (node->color == BLACK ? 1 : 0);
    return state;
}

bool RedBlackTree::validate(std::string& reason) const {
    reason.clear();

    if (root_ == nil_) {
        return true;  // tree kosong sah
    }

    // Properti 2: root hitam.
    if (root_->color != BLACK) {
        reason = "root is not black";
        return false;
    }

    int blackHeight = 0;
    const ValidationState state = checkNode(root_, "", "", false, false, 0,
                                            blackHeight);
    if (!state.ok) {
        reason = state.reason;
        return false;
    }
    return true;
}
