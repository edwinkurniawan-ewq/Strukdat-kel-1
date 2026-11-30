#pragma once

#include <string>
#include <vector>

#include <SDL.h>

#include "Dictionary.hpp"
#include "SearchGimmick.hpp"
#include "imgui.h"

/**
 * Seluruh tampilan aplikasi: search panel, hasil, pop-up gimmick kejutan,
 * riwayat, autocomplete, status, dan visualizer Red-Black Tree.
 */
class AppUI {
public:
    AppUI(Dictionary& dictionary,
          SDL_Window* window,
          SDL_Renderer* renderer,
          const std::string& initialMessage);
    ~AppUI();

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

    SDL_Texture* bgTexture_;
    SearchGimmickManager gimmickManager_;

    void loadBackgroundTexture(const char* path);
    void performSearch();
    void setQuery(const std::string& value);
    void refreshSuggestions();

    void drawHeader();
    void drawSearchPanel();
    void drawResultPanel();
    void drawStatusPanel();
    void drawVisualizer();
};