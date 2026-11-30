#include "Dictionary.hpp"

#include "BSODEasterEgg.hpp"
#include "DictionaryData.hpp"
#include "GlitchEasterEgg.hpp"
#include "MatrixEasterEgg.hpp"
#include "MemeEasterEgg.hpp"
#include "TerminalEasterEgg.hpp"
#include "TextUtil.hpp"

Dictionary::Dictionary() = default;

Dictionary::~Dictionary() {
    clearEggs();
}

void Dictionary::clearEggs() {
    for (std::size_t i = 0; i < eggs_.size(); ++i) {
        delete eggs_[i].egg;  // aman bila nullptr
    }
    eggs_.clear();
}

EasterEgg* Dictionary::eggForKind(const std::string& kind) {
    // Satu instance per jenis gimmick, dipakai bersama oleh kedua tree.
    for (std::size_t i = 0; i < eggs_.size(); ++i) {
        if (eggs_[i].kind == kind) {
            return eggs_[i].egg;
        }
    }

    EasterEgg* created = nullptr;
    if (kind == "BSOD") {
        created = new BSODEasterEgg();
    } else if (kind == "MATRIX") {
        created = new MatrixEasterEgg();
    } else if (kind == "MEME") {
        created = new MemeEasterEgg();
    } else if (kind == "GLITCH") {
        created = new GlitchEasterEgg();
    } else if (kind == "TERMINAL") {
        created = new TerminalEasterEgg();
    }
    // "NONE" dan jenis unknown sengaja tetap nullptr.

    EggBinding binding;
    binding.kind = kind;
    binding.egg = created;
    eggs_.push_back(binding);
    return created;
}

bool Dictionary::load(const std::string& path, std::string& message) {
    std::vector<DictionaryData::Term> terms;
    std::string loadError;
    if (!DictionaryData::loadFromFile(path, terms, loadError)) {
        message = loadError;
        return false;
    }

    clearEggs();
    indonesianToEnglish_.clear();
    englishToIndonesian_.clear();

    std::size_t inserted = 0;
    for (std::size_t i = 0; i < terms.size(); ++i) {
        const DictionaryData::Term& term = terms[i];
        EasterEgg* egg = eggForKind(term.eggKind);

        TreeRecord idToEn;
        idToEn.key = term.indonesian;
        idToEn.translation = term.english;
        idToEn.description = term.description;
        idToEn.category = term.category;
        idToEn.gimmick = egg;

        TreeRecord enToId;
        enToId.key = term.english;
        enToId.translation = term.indonesian;
        enToId.description = term.description;
        enToId.category = term.category;
        enToId.gimmick = egg;

        const bool insertedIdToEn = indonesianToEnglish_.insert(idToEn);
        const bool insertedEnToId = englishToIndonesian_.insert(enToId);
        if (insertedIdToEn && insertedEnToId) {
            ++inserted;
        }
    }

    message = "Loaded " + std::to_string(inserted) + " term(s) from " + path;
    if (!loadError.empty()) {
        message += " (" + loadError + ")";
    }
    return inserted > 0;
}

std::size_t Dictionary::size() const {
    return indonesianToEnglish_.size();
}

LookupResult Dictionary::lookup(const std::string& query,
                                Direction direction) const {
    LookupResult result;
    result.query = TextUtil::normalizeKey(query);

    if (result.query.empty()) {
        result.message = "EMPTY INPUT - type a word first.";
        return result;
    }

    const RedBlackTree& tree = (direction == Direction::IndonesianToEnglish)
                                   ? indonesianToEnglish_
                                   : englishToIndonesian_;

    TreeRecord record;
    if (!tree.search(result.query, record)) {
        result.message = "NOT FOUND - no entry for '" + result.query + "'.";
        return result;
    }

    result.found = true;
    result.translation = record.translation;
    result.description = record.description;
    result.category = record.category;
    result.gimmick = record.gimmick;
    result.message = "FOUND - matched via Red-Black Tree search.";
    return result;
}

std::vector<std::string> Dictionary::suggestions(
    const std::string& prefix,
    Direction direction,
    std::size_t maxCount) const {
    std::vector<std::string> output;
    if (maxCount == 0) {
        return output;
    }

    const std::string normalizedPrefix = TextUtil::normalizeKey(prefix);
    const RedBlackTree& tree = (direction == Direction::IndonesianToEnglish)
                                   ? indonesianToEnglish_
                                   : englishToIndonesian_;
    const std::vector<NodeView> nodes = tree.dumpNodes();

    for (std::size_t i = 0; i < nodes.size() && output.size() < maxCount; ++i) {
        if (TextUtil::startsWith(nodes[i].key, normalizedPrefix)) {
            output.push_back(nodes[i].key);
        }
    }
    return output;
}

std::vector<NodeView> Dictionary::treeNodes(Direction direction) const {
    const RedBlackTree& tree = (direction == Direction::IndonesianToEnglish)
                                   ? indonesianToEnglish_
                                   : englishToIndonesian_;
    return tree.dumpNodes();
}

bool Dictionary::validate(std::string& reason) const {
    if (!indonesianToEnglish_.validate(reason)) {
        reason = "ID->EN tree: " + reason;
        return false;
    }
    if (!englishToIndonesian_.validate(reason)) {
        reason = "EN->ID tree: " + reason;
        return false;
    }
    reason.clear();
    return true;
}
