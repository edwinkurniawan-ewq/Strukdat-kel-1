#include "AppUI.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdio>

#include "EggDrawUtil.hpp"
#include "TextUtil.hpp"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#endif
#include "../libs/stb_image.h"

namespace {

// Palet Warna Red-Black Tree (Merah, Hitam, & Putih Bersih)
const ImVec4 kCrimson(0.98f, 0.22f, 0.28f, 1.00f);     // Merah menyala utama (Red Node / Judul)
const ImVec4 kPureWhite(0.96f, 0.95f, 0.95f, 1.00f);   // Putih bersih untuk teks utama & subjudul
const ImVec4 kSoftWhite(0.82f, 0.80f, 0.81f, 1.00f);   // Putih lembut untuk teks sekunder
const ImVec4 kMutedGray(0.55f, 0.52f, 0.53f, 1.00f);   // Abu-abu gelap untuk placeholder
const ImVec4 kAmberAlert(1.00f, 0.65f, 0.20f, 1.00f);  // Aksen panah penunjuk

void insertSorted(std::vector<std::string>& values, const std::string& value) {
    std::size_t position = values.size();
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (value < values[i]) {
            position = i;
            break;
        }
    }
    values.insert(values.begin() + static_cast<std::ptrdiff_t>(position), value);
}

int indexOf(const std::vector<std::string>& values, const std::string& value) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] == value) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

}  // namespace

AppUI::AppUI(Dictionary& dictionary,
             SDL_Window* window,
             SDL_Renderer* renderer,
             const std::string& initialMessage)
    : dictionary_(dictionary),
      window_(window),
      renderer_(renderer),
      direction_(Direction::IndonesianToEnglish),
      hasSearched_(false),
      showVisualizer_(false),
      statusMessage_(initialMessage),
      bgTexture_(nullptr) {
    query_[0] = '\0';

    std::string reason;
    if (dictionary_.validate(reason)) {
        validationMessage_ = "RBT: 5 properties OK";
    } else {
        validationMessage_ = "RBT ERROR: " + reason;
    }

    loadBackgroundTexture("assets/bg.jpg");
}

AppUI::~AppUI() {
    if (bgTexture_ != nullptr) {
        SDL_DestroyTexture(bgTexture_);
        bgTexture_ = nullptr;
    }
}

void AppUI::loadBackgroundTexture(const char* path) {
    if (renderer_ == nullptr) {
        return;
    }

    int w = 0;
    int h = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path, &w, &h, &channels, 4);
    if (data == nullptr) {
        data = stbi_load("../assets/bg.jpg", &w, &h, &channels, 4);
    }
    if (data == nullptr) {
        return;
    }

    SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormatFrom(
        data, w, h, 32, w * 4, SDL_PIXELFORMAT_RGBA32);
    if (surf != nullptr) {
        bgTexture_ = SDL_CreateTextureFromSurface(renderer_, surf);
        SDL_FreeSurface(surf);
    }
    stbi_image_free(data);
}

void AppUI::setQuery(const std::string& value) {
    std::snprintf(query_, sizeof(query_), "%s", value.c_str());
}

void AppUI::performSearch() {
    const std::string rawQuery = TextUtil::trim(query_);
    result_ = dictionary_.lookup(rawQuery, direction_);
    hasSearched_ = true;
    statusMessage_ = result_.message;

    gimmickManager_.TriggerByKeyword(rawQuery);

    if (result_.found) {
        HistoryItem item;
        item.query = result_.query;
        item.direction = direction_;
        history_.push_back(item);
        if (history_.size() > 8) {
            history_.erase(history_.begin());
        }
    }
    suggestions_.clear();
}

void AppUI::refreshSuggestions() {
    if (query_[0] == '\0') {
        suggestions_.clear();
        return;
    }
    suggestions_ = dictionary_.suggestions(query_, direction_, 6);
}

void AppUI::render() {
    const ImGuiIO& io = ImGui::GetIO();

    // 1. Render background hujan kode merah penuh
    if (bgTexture_ != nullptr) {
        ImGui::GetBackgroundDrawList()->AddImage(
            reinterpret_cast<ImTextureID>(bgTexture_),
            ImVec2(0.0f, 0.0f),
            io.DisplaySize);
    }

    // 2. Terapkan Style & Color Palette Merah-Hitam + Teks Putih Bersih
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.PopupRounding = 8.0f;
    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;

    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.96f, 0.95f, 0.95f, 1.00f));          // Menimpa teks hijau bawaan jadi putih bersih
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(0.55f, 0.52f, 0.53f, 1.00f));  // Teks non-aktif abu-abu netral
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.03f, 0.04f, 0.80f));      // Hitam pekat transparan
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.06f, 0.04f, 0.05f, 0.76f));       // Hitam arang (Black Node)
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.07f, 0.04f, 0.05f, 0.96f));       // Hitam pekat solid untuk popup
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.78f, 0.14f, 0.20f, 0.65f));        // Garis tepi merah menyala

    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.11f, 0.06f, 0.07f, 0.88f));       // Kotak input hitam kemerahan
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.20f, 0.08f, 0.10f, 0.92f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.28f, 0.10f, 0.13f, 0.95f));

    ImGui::PushStyleColor(ImGuiCol_TitleBg, ImVec4(0.08f, 0.03f, 0.04f, 0.95f));       // Title bar popup non-aktif (Hitam-Merah)
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(0.65f, 0.10f, 0.16f, 0.98f)); // Title bar popup aktif (Merah Crimson)

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.68f, 0.10f, 0.16f, 0.90f));        // Tombol merah tua (Red Node)
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.86f, 0.16f, 0.22f, 0.98f)); // Merah terang saat hover
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.48f, 0.07f, 0.11f, 1.00f));

    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.65f, 0.12f, 0.18f, 0.70f));        // Sorotan item terpilih
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.80f, 0.16f, 0.22f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.92f, 0.20f, 0.26f, 0.95f));

    ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(1.00f, 0.25f, 0.30f, 1.00f));     // Titik radio button merah
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(0.70f, 0.14f, 0.20f, 0.55f));     // Garis pemisah merah
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0.05f, 0.03f, 0.04f, 0.60f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImVec4(0.65f, 0.12f, 0.18f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImVec4(0.85f, 0.18f, 0.24f, 0.95f));

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);

    ImGui::Begin("Main", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoBringToFrontOnFocus);

    drawHeader();

    float leftWidth = io.DisplaySize.x * 0.36f;
    if (leftWidth < 290.0f) {
        leftWidth = 290.0f;
    }
    if (leftWidth > 440.0f) {
        leftWidth = 440.0f;
    }

    if (ImGui::BeginChild("searchPanel", ImVec2(leftWidth, -78.0f),
                          ImGuiChildFlags_Borders)) {
        drawSearchPanel();
    }
    ImGui::EndChild();

    ImGui::SameLine();

    if (ImGui::BeginChild("resultPanel", ImVec2(0.0f, -78.0f),
                          ImGuiChildFlags_Borders)) {
        drawResultPanel();
    }
    ImGui::EndChild();

    drawStatusPanel();
    ImGui::End();

    // 3. Render modal pop-up kejutan & animasi interaktif
    gimmickManager_.UpdateAndRender();

    ImGui::PopStyleColor(22);
}

void AppUI::drawHeader() {
    ImGui::TextColored(kCrimson, "THE PROGRAMMER'S NIGHTMARE  //  KAMUS RED-BLACK TREE");
    ImGui::TextColored(kSoftWhite,
                       "STRUKDAT GROUP 1 | INDONESIA <-> ENGLISH | "
                       "RED-BLACK TREE ENGINE");

    int width = 0;
    int height = 0;
    if (window_ != nullptr) {
        SDL_GetWindowSize(window_, &width, &height);
        ImGui::SameLine();
        ImGui::TextColored(kMutedGray, "[%d x %d]", width, height);
    }
    ImGui::Separator();
}

void AppUI::drawSearchPanel() {
    ImGui::TextColored(kCrimson, "// SEARCH TERMINAL");
    ImGui::Spacing();

    int directionValue = static_cast<int>(direction_);
    if (ImGui::RadioButton("ID -> EN", &directionValue, 0)) {
        direction_ = Direction::IndonesianToEnglish;
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("EN -> ID", &directionValue, 1)) {
        direction_ = Direction::EnglishToIndonesian;
    }

    ImGui::TextColored(kPureWhite, "MODE: %s", direction_ == Direction::IndonesianToEnglish
                                                   ? "Indonesia -> English"
                                                   : "English -> Indonesia");

    ImGui::Spacing();
    ImGui::TextColored(kSoftWhite, "QUERY >");
    if (ImGui::InputText("##query", query_, sizeof(query_),
                         ImGuiInputTextFlags_EnterReturnsTrue)) {
        performSearch();
    }
    if (ImGui::Button("SEARCH")) {
        performSearch();
    }
    ImGui::SameLine();
    if (ImGui::Button("CLEAR")) {
        query_[0] = '\0';
        suggestions_.clear();
        result_ = LookupResult();
        hasSearched_ = false;
        statusMessage_ = "Input cleared. Ready for a new query.";
    }

    ImGui::Spacing();
    refreshSuggestions();
    ImGui::TextColored(kSoftWhite, "AUTOCOMPLETE (%d)",
                       static_cast<int>(suggestions_.size()));
    if (ImGui::BeginChild("suggestions", ImVec2(0.0f, 108.0f),
                          ImGuiChildFlags_Borders)) {
        if (suggestions_.empty()) {
            ImGui::TextColored(kMutedGray, "Type at least one character...");
        } else {
            for (std::size_t i = 0; i < suggestions_.size(); ++i) {
                if (ImGui::Selectable(suggestions_[i].c_str())) {
                    setQuery(suggestions_[i]);
                    performSearch();
                }
            }
        }
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ImGui::TextColored(kSoftWhite, "HISTORY (%d)",
                       static_cast<int>(history_.size()));
    if (ImGui::BeginChild("history", ImVec2(0.0f, 96.0f),
                          ImGuiChildFlags_Borders)) {
        if (history_.empty()) {
            ImGui::TextColored(kMutedGray, "No successful search yet.");
        } else {
            for (std::size_t i = 0; i < history_.size(); ++i) {
                const std::string label = history_[i].query +
                    (history_[i].direction == Direction::IndonesianToEnglish
                         ? "  [ID>EN]" : "  [EN>ID]");
                if (ImGui::Selectable(label.c_str())) {
                    direction_ = history_[i].direction;
                    setQuery(history_[i].query);
                    performSearch();
                }
            }
        }
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextColored(kPureWhite, "TERMS LOADED: %d", static_cast<int>(dictionary_.size()));
    ImGui::TextColored(kCrimson, "%s", validationMessage_.c_str());
}

void AppUI::drawResultPanel() {
    ImGui::TextColored(kCrimson, "// TRANSLATION RESULT");
    ImGui::Separator();

    if (!hasSearched_) {
        ImGui::TextColored(kMutedGray, "Awaiting query. Type a term and press SEARCH.");
        ImGui::Spacing();
        ImGui::TextColored(kSoftWhite, "Examples: segmentation fault | memory leak | rekursi");
        return;
    }

    if (!result_.found) {
        ImGui::TextColored(kCrimson, "[ NOT FOUND ]");
        ImGui::TextWrapped("%s", result_.message.c_str());
        ImGui::Spacing();
        ImGui::TextColored(kMutedGray, "Try the other direction or check the spelling.");
        return;
    }

    ImGui::TextColored(kSoftWhite, "QUERY");
    ImGui::TextColored(kPureWhite, "%s", result_.query.c_str());
    ImGui::TextColored(kAmberAlert, "     |\n     v");
    ImGui::TextColored(kSoftWhite, "TRANSLATION");
    ImGui::SetWindowFontScale(1.25f);
    ImGui::TextColored(kCrimson, "%s", result_.translation.c_str());
    ImGui::SetWindowFontScale(1.0f);

    ImGui::Spacing();
    ImGui::TextColored(kSoftWhite, "CATEGORY: %s", result_.category.c_str());
    ImGui::TextColored(kSoftWhite, "DESCRIPTION");
    ImGui::TextWrapped("%s", result_.description.c_str());

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    if (ImGui::Button(showVisualizer_ ? "HIDE RED-BLACK TREE"
                                      : "SHOW RED-BLACK TREE")) {
        showVisualizer_ = !showVisualizer_;
    }
    if (showVisualizer_) {
        drawVisualizer();
    }
}

void AppUI::drawStatusPanel() {
    ImGui::Separator();
    ImGui::TextColored(kCrimson, "STATUS >");
    ImGui::SameLine();
    ImGui::TextColored(kPureWhite, "%s", statusMessage_.c_str());
    ImGui::SameLine();
    ImGui::TextColored(kMutedGray, "| RBT search O(log n) | Esc/close to exit");
}

void AppUI::drawVisualizer() {
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextColored(kCrimson, "// RED-BLACK TREE VISUALIZER");

    const std::vector<NodeView> nodes = dictionary_.treeNodes(direction_);
    if (nodes.empty()) {
        ImGui::TextColored(kMutedGray, "Tree is empty.");
        return;
    }

    std::vector<std::string> sortedKeys;
    sortedKeys.reserve(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        insertSorted(sortedKeys, nodes[i].key);
    }

    const ImVec2 available = ImGui::GetContentRegionAvail();
    float columnWidth = (available.x - 12.0f) /
                        static_cast<float>(sortedKeys.size());
    if (columnWidth < 16.0f) {
        columnWidth = 16.0f;
    }

    std::vector<VisualNode> positions(nodes.size());
    float maxY = 40.0f;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const int column = indexOf(sortedKeys, nodes[i].key);
        positions[i].x = (static_cast<float>(column) + 0.5f) * columnWidth;
        positions[i].y = 16.0f + static_cast<float>(nodes[i].depth) * 52.0f;
        if (positions[i].y + 26.0f > maxY) {
            maxY = positions[i].y + 26.0f;
        }
    }

    const ImVec2 origin = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(0.0f, maxY + 10.0f));
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    for (std::size_t i = 0; i < nodes.size(); ++i) {
        if (nodes[i].parentKey.empty()) {
            continue;
        }
        int parentIndex = -1;
        for (std::size_t p = 0; p < nodes.size(); ++p) {
            if (nodes[p].key == nodes[i].parentKey) {
                parentIndex = static_cast<int>(p);
                break;
            }
        }
        if (parentIndex >= 0) {
            drawList->AddLine(
                ImVec2(origin.x + positions[parentIndex].x,
                       origin.y + positions[parentIndex].y + 10.0f),
                ImVec2(origin.x + positions[i].x, origin.y + positions[i].y),
                IM_COL32(210, 55, 70, 200), 1.2f);
        }
    }

    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const ImVec2 center(origin.x + positions[i].x,
                            origin.y + positions[i].y);
        const float textWidth = ImGui::CalcTextSize(nodes[i].key.c_str()).x;
        const float boxHalfWidth = textWidth * 0.5f + 6.0f;

        const ImU32 fill = nodes[i].red ? IM_COL32(145, 22, 34, 255)   // RED Node
                                        : IM_COL32(16, 14, 18, 255);   // BLACK Node
        const ImU32 border = nodes[i].red ? IM_COL32(255, 75, 90, 255)
                                          : IM_COL32(130, 120, 125, 255);
        drawList->AddRectFilled(
            ImVec2(center.x - boxHalfWidth, center.y - 8.0f),
            ImVec2(center.x + boxHalfWidth, center.y + 10.0f), fill);
        drawList->AddRect(
            ImVec2(center.x - boxHalfWidth, center.y - 8.0f),
            ImVec2(center.x + boxHalfWidth, center.y + 10.0f), border, 2.0f);
        drawEggText(drawList,
                    ImVec2(center.x - textWidth * 0.5f, center.y - 6.0f),
                    IM_COL32(245, 240, 240, 255), nodes[i].key.c_str(), 11.0f);
    }

    ImGui::TextColored(kSoftWhite,
                       "Crimson box = RED node | Obsidian box = BLACK node | "
                       "x-axis = inorder position");
}