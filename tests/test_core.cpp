#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "BSODEasterEgg.hpp"
#include "Dictionary.hpp"
#include "GlitchEasterEgg.hpp"
#include "MatrixEasterEgg.hpp"
#include "MemeEasterEgg.hpp"
#include "RedBlackTree.hpp"
#include "TerminalEasterEgg.hpp"
#include "TextUtil.hpp"

namespace {

int failures = 0;

void check(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cout << "  [FAIL] " << message << std::endl;
    }
}

const NodeView* findView(const std::vector<NodeView>& views,
                         const std::string& key) {
    for (std::size_t i = 0; i < views.size(); ++i) {
        if (views[i].key == key) {
            return &views[i];
        }
    }
    return nullptr;
}

void testTextUtil() {
    std::cout << "[TEST] TextUtil normalization" << std::endl;
    check(TextUtil::normalizeKey("  STACK   OVERFLOW ") ==
              "stack overflow",
          "trim + lowercase + collapse spaces");
    check(TextUtil::normalizeKey("").empty(), "empty input stays empty");
    check(TextUtil::startsWith("memory leak", "mem"), "prefix check works");
    check(!TextUtil::startsWith("memory leak", "xyz"), "prefix rejection");
}

void testSingleInsertSearchDuplicate() {
    std::cout << "[TEST] RBT single insert / duplicate / search" << std::endl;
    RedBlackTree tree;
    std::string reason;

    check(tree.size() == 0, "new tree is empty");
    check(tree.validate(reason), "empty tree is valid");

    check(tree.insert("Compiler", "kompilator"), "first insert succeeds");
    check(tree.size() == 1, "size becomes 1");
    check(tree.validate(reason), "single-node tree is valid");

    std::string translation;
    EasterEgg* gimmick = reinterpret_cast<EasterEgg*>(0x1);
    check(tree.search("  COMPILER  ", translation, gimmick),
          "case-insensitive search with spaces");
    check(translation == "kompilator", "translation is correct");
    check(gimmick == nullptr, "default gimmick is null");

    check(!tree.insert("compiler", "duplikat"), "duplicate insert rejected");
    check(tree.size() == 1, "duplicate does not change size");
    check(!tree.search("missing", translation, gimmick), "missing key rejected");
    check(tree.validate(reason), "tree valid after duplicate attempt");
}

void testSequentialAndReverseInsert() {
    std::cout << "[TEST] RBT sequential and reverse insertion" << std::endl;

    RedBlackTree ascending;
    RedBlackTree descending;
    std::string reason;

    for (int i = 0; i < 160; ++i) {
        std::string key = "k" + std::to_string(i);
        ascending.insert(key, "terjemahan " + key);

        std::string reverseKey = "k" + std::to_string(159 - i);
        descending.insert(reverseKey, "terjemahan " + reverseKey);

        if (!ascending.validate(reason)) {
            check(false, ("ascending invalid: " + reason).c_str());
            break;
        }
        if (!descending.validate(reason)) {
            check(false, ("descending invalid: " + reason).c_str());
            break;
        }
    }

    check(ascending.size() == 160, "ascending size = 160");
    check(descending.size() == 160, "descending size = 160");
    check(ascending.validate(reason), "ascending tree valid");
    check(descending.validate(reason), "descending tree valid");

    const std::vector<std::string> keys = ascending.inorderKeys();
    check(keys.size() == 160, "inorder traversal count");
    bool sorted = true;
    for (std::size_t i = 1; i < keys.size(); ++i) {
        if (!(keys[i - 1] < keys[i])) {
            sorted = false;
            break;
        }
    }
    check(sorted, "inorder keys are strictly sorted (BST property)");

    // RBT dengan 160 node harus jauh lebih pendek dari linked list (160).
    check(ascending.height() <= 16, "height stays logarithmic");
    check(descending.height() <= 16, "reverse height stays logarithmic");
}

void testRotationsAndRecoloring() {
    std::cout << "[TEST] RBT rotations and recoloring" << std::endl;
    std::string reason;

    // 10,20,30 memicu left rotation pada node 10.
    RedBlackTree leftCase;
    leftCase.insert("10", "a");
    leftCase.insert("20", "b");
    leftCase.insert("30", "c");
    const std::vector<NodeView> leftViews = leftCase.dumpNodes();
    const NodeView* leftRoot = findView(leftViews, "20");
    check(leftRoot != nullptr && leftRoot->depth == 0,
          "left rotation raises key 20 to root");
    check(leftRoot != nullptr && leftRoot->leftKey == "10" &&
              leftRoot->rightKey == "30",
          "left rotation keeps correct children");
    check(leftCase.validate(reason), "left-rotation tree valid");

    // 30,20,10 memicu right rotation pada node 30.
    RedBlackTree rightCase;
    rightCase.insert("30", "a");
    rightCase.insert("20", "b");
    rightCase.insert("10", "c");
    const std::vector<NodeView> rightViews = rightCase.dumpNodes();
    const NodeView* rightRoot = findView(rightViews, "20");
    check(rightRoot != nullptr && rightRoot->depth == 0,
          "right rotation raises key 20 to root");
    check(rightRoot != nullptr && rightRoot->leftKey == "10" &&
              rightRoot->rightKey == "30",
          "right rotation keeps correct children");
    check(rightCase.validate(reason), "right-rotation tree valid");

    // 10,5,15,2 memicu recoloring (paman merah) lalu root tetap hitam.
    RedBlackTree recolorCase;
    recolorCase.insert("10", "a");
    recolorCase.insert("5", "b");
    recolorCase.insert("15", "c");
    recolorCase.insert("2", "d");
    const std::vector<NodeView> colorViews = recolorCase.dumpNodes();
    const NodeView* rootView = findView(colorViews, "10");
    const NodeView* parentView = findView(colorViews, "5");
    const NodeView* uncleView = findView(colorViews, "15");
    check(rootView != nullptr && !rootView->red, "root recolored black");
    check(parentView != nullptr && !parentView->red,
          "parent recolored black after red-uncle case");
    check(uncleView != nullptr && !uncleView->red,
          "uncle recolored black after red-uncle case");
    check(recolorCase.validate(reason), "recoloring tree valid");

    // Parent pointer harus konsisten: anak menunjuk ke root yang benar.
    check(rightRoot != nullptr && findView(rightViews, "10")->parentKey == "20",
          "left child parent pointer correct");
    check(rightRoot != nullptr && findView(rightViews, "30")->parentKey == "20",
          "right child parent pointer correct");
}

void testDictionary(const std::string& dataPath) {
    std::cout << "[TEST] Dictionary two-way search" << std::endl;
    Dictionary dictionary;
    std::string message;

    check(dictionary.load(dataPath, message),
          ("dictionary loaded: " + message).c_str());
    check(dictionary.size() >= 15, "at least 15 terms loaded");
    check(dictionary.validate(message), "both RBT instances valid");

    LookupResult idToEn = dictionary.lookup("  SEGMENTATION   FAULT ",
                                           Direction::EnglishToIndonesian);
    check(idToEn.found, "EN->ID finds segmentation fault with odd spacing");
    check(idToEn.translation == "kesalahan segmen", "EN->ID translation");
    check(idToEn.gimmick != nullptr, "EN->ID gimmick attached");

    LookupResult enToId = dictionary.lookup("KESALAHAN SEGMEN",
                                           Direction::IndonesianToEnglish);
    check(enToId.found, "ID->EN is case-insensitive");
    check(enToId.translation == "segmentation fault", "ID->EN translation");
    check(!enToId.description.empty(), "description present");
    check(!enToId.category.empty(), "category present");

    // Arah dibalik: kunci Inggris tidak boleh ditemukan di tree Indonesia.
    LookupResult wrongDirection = dictionary.lookup("memory leak",
                                                  Direction::IndonesianToEnglish);
    check(!wrongDirection.found, "wrong direction returns not found");

    check(!dictionary.lookup("", Direction::IndonesianToEnglish).found,
          "empty query handled");
    check(!dictionary.lookup("   ", Direction::IndonesianToEnglish).found,
          "whitespace-only query handled");
    check(!dictionary.lookup("does not exist", Direction::EnglishToIndonesian).found,
          "unknown term handled");

    const std::vector<std::string> idSuggestions =
        dictionary.suggestions("ke", Direction::IndonesianToEnglish, 5);
    check(!idSuggestions.empty(), "ID autocomplete returns suggestions");
    const std::vector<std::string> enSuggestions =
        dictionary.suggestions("MEM", Direction::EnglishToIndonesian, 5);
    check(!enSuggestions.empty(), "EN autocomplete is case-insensitive");
    check(enSuggestions[0] == "memory leak", "autocomplete prefix matches");
}

// Subclass kecil untuk membuktikan virtual dispatch melalui EasterEgg*.
class CountingEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer*) override { ++calls; }
    int calls = 0;
};

void testPolymorphism(const std::string& dataPath) {
    std::cout << "[TEST] Easter Egg polymorphism" << std::endl;

    CountingEgg counter;
    RedBlackTree tree;
    tree.insert("test", "placeholder", &counter);

    EasterEgg* fromTree = nullptr;
    std::string translation;
    check(tree.search("TEST", translation, fromTree), "egg pointer searchable");
    check(fromTree == &counter, "exact egg pointer returned");

    EasterEgg* basePointer = fromTree;
    basePointer->renderUI(nullptr);
    basePointer->renderUI(nullptr);
    check(counter.calls == 2, "virtual renderUI called through base pointer");

    Dictionary dictionary;
    std::string message;
    check(dictionary.load(dataPath, message), "dictionary loaded for egg test");

    check(dynamic_cast<BSODEasterEgg*>(
              dictionary.lookup("segmentation fault",
                                Direction::EnglishToIndonesian).gimmick) != nullptr,
          "BSOD egg wired to segmentation fault");
    check(dynamic_cast<MatrixEasterEgg*>(
              dictionary.lookup("recursion",
                                Direction::EnglishToIndonesian).gimmick) != nullptr,
          "Matrix egg wired to recursion");
    check(dynamic_cast<MemeEasterEgg*>(
              dictionary.lookup("merge conflict",
                                Direction::EnglishToIndonesian).gimmick) != nullptr,
          "Meme egg wired to merge conflict");
    check(dynamic_cast<GlitchEasterEgg*>(
              dictionary.lookup("infinite loop",
                                Direction::EnglishToIndonesian).gimmick) != nullptr,
          "Glitch egg wired to infinite loop");
    check(dynamic_cast<TerminalEasterEgg*>(
              dictionary.lookup("memory leak",
                                Direction::EnglishToIndonesian).gimmick) != nullptr,
          "Terminal egg wired to memory leak");
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string dataPath = (argc > 1) ? argv[1] : "data/dictionary.csv";

    std::cout << "=== STRUKDAT GROUP 1 - CORE TEST SUITE ===" << std::endl;
    testTextUtil();
    testSingleInsertSearchDuplicate();
    testSequentialAndReverseInsert();
    testRotationsAndRecoloring();
    testDictionary(dataPath);
    testPolymorphism(dataPath);

    if (failures == 0) {
        std::cout << "ALL CORE TESTS PASSED" << std::endl;
        return EXIT_SUCCESS;
    }

    std::cout << failures << " CHECK(S) FAILED" << std::endl;
    return EXIT_FAILURE;
}
