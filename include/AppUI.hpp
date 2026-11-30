#pragma once

#include <string>
#include <vector>

#include <SDL.h>

#include "Dictionary.hpp"
#include "imgui.h"

/**
 * Seluruh tampilan aplikasi: search panel, hasil, gimmick, riwayat,
 * autocomplete, status, dan visualizer Red-Black Tree.
 * Semua widget terhubung ke Dictionary (tidak ada tombol dekoratif).
 */
class AppUI {
public:
    AppUI(Dictionary& dictionary,
          SDL_Window* window,
          SDL_Renderer* renderer,
          const std::string& initialMessage);

    void render();

private:
    struct HistoryItem {
        std::string query;
        Direction direction = Direction::IndonesianToEnglish;
    };

    struct VisualNode {
        float x = 0.0f;
        float y = 0.0f;
    };

    Dictionary& dictionary_;
    SDL_Window* window_;
    SDL_Renderer* renderer_;

    char query_[128];
    Direction direction_;
    LookupResult result_;
    bool hasSearched_;
    std::vector<HistoryItem> history_;
    std::vector<std::string> suggestions_;
    bool showVisualizer_;
    std::string statusMessage_;
    std::string validationMessage_;

    void performSearch();
    void setQuery(const std::string& value);
    void refreshSuggestions();

    void drawMatrixBackdrop(const ImVec2& windowPos, const ImVec2& windowSize);
    void drawHeader();
    void drawSearchPanel();
    void drawResultPanel();
    void drawStatusPanel();
    void drawVisualizer();
};
