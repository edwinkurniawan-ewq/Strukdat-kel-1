#include "AppUI.hpp"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cstddef>
#include <cstdio>
#include <filesystem>

#include "EggDrawUtil.hpp"
#include "TextUtil.hpp"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#endif
#include "../libs/stb_image.h"

namespace {

// Palet Warna Red-Black Tree (Obsidian Black, Crimson Red & Crisp White)
const ImVec4 kCrimson(0.96f, 0.24f, 0.30f, 1.00f);
const ImVec4 kCrimsonBright(1.00f, 0.36f, 0.40f, 1.00f);
const ImVec4 kPureWhite(0.97f, 0.96f, 0.96f, 1.00f);
const ImVec4 kSoftWhite(0.84f, 0.81f, 0.82f, 1.00f);
const ImVec4 kMutedGray(0.58f, 0.54f, 0.56f, 1.00f);
const ImVec4 kAmberGold(1.00f, 0.72f, 0.24f, 1.00f);
const ImVec4 kEmeraldOk(0.32f, 0.86f, 0.52f, 1.00f);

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

void drawBadge(const char* text, const ImVec4& bgColor, const ImVec4& borderColor,
               const ImVec4& textColor) {
    const ImVec2 pad(10.0f, 4.0f);
    const ImVec2 textSize = ImGui::CalcTextSize(text);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const ImVec2 boxMax(pos.x + textSize.x + pad.x * 2.0f,
                        pos.y + textSize.y + pad.y * 2.0f);

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddRectFilled(pos, boxMax, ImGui::ColorConvertFloat4ToU32(bgColor), 6.0f);
    drawList->AddRect(pos, boxMax, ImGui::ColorConvertFloat4ToU32(borderColor), 6.0f, 0, 1.2f);
    drawList->AddText(ImVec2(pos.x + pad.x, pos.y + pad.y),
                      ImGui::ColorConvertFloat4ToU32(textColor), text);

    ImGui::Dummy(ImVec2(boxMax.x - pos.x, boxMax.y - pos.y));
}

}  // namespace

AppUI::AppUI(Dictionary& dictionary,
             SDL_Window* window,
             SDL_Renderer* renderer,
             const std::string& initialMessage,
             ImFont* titleFont,
             ImFont* headingFont)
    : dictionary_(dictionary),
      window_(window),
      renderer_(renderer),
      direction_(Direction::IndonesianToEnglish),
      hasSearched_(false),
      showVisualizer_(false),
      statusMessage_(initialMessage),
      bgTexture_(nullptr),
      bgWidth_(0),
      bgHeight_(0),
      selectedBgIndex_(0),
      bgOverlayAlpha_(0.28f),
      openBgPopup_(false),
      titleFont_(titleFont),
      headingFont_(headingFont) {
    query_[0] = '\0';

    std::string reason;
    if (dictionary_.validate(reason)) {
        validationMessage_ = "RBT: 5 properties OK";
    } else {
        validationMessage_ = "RBT ERROR: " + reason;
    }

    refreshBackgroundOptions();
    if (!bgOptions_.empty()) {
        selectBackground(0);
    }
}

AppUI::~AppUI() {
    if (bgTexture_ != nullptr) {
        SDL_DestroyTexture(bgTexture_);
        bgTexture_ = nullptr;
    }
}

void AppUI::loadBackgroundTexture(const char* path) {
    if (renderer_ == nullptr || path == nullptr || path[0] == '\0') {
        return;
    }

    int w = 0;
    int h = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path, &w, &h, &channels, 4);
    if (data == nullptr) {
        return;
    }

    SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormatFrom(
        data, w, h, 32, w * 4, SDL_PIXELFORMAT_RGBA32);
    if (surf != nullptr) {
        bgTexture_ = SDL_CreateTextureFromSurface(renderer_, surf);
        if (bgTexture_ != nullptr) {
            bgWidth_ = w;
            bgHeight_ = h;
        }
        SDL_FreeSurface(surf);
    }
    stbi_image_free(data);
}

void AppUI::refreshBackgroundOptions() {
    namespace fs = std::filesystem;
    const std::string previousPath =
        (selectedBgIndex_ >= 0 &&
         selectedBgIndex_ < static_cast<int>(bgOptions_.size()))
            ? bgOptions_[selectedBgIndex_].path
            : "";

    bgOptions_.clear();

    std::error_code ec;
    std::string defaultBgPath = "assets/bg.jpg";
    if (!fs::exists(defaultBgPath, ec) && fs::exists("../assets/bg.jpg", ec)) {
        defaultBgPath = "../assets/bg.jpg";
    }
    bgOptions_.push_back({"Default (bg.jpg)", defaultBgPath});

    std::string customDir = "assets/backgrounds";
    if (!fs::exists(customDir, ec)) {
        if (fs::exists("../assets/backgrounds", ec)) {
            customDir = "../assets/backgrounds";
        } else {
            fs::create_directories(customDir, ec);
        }
    }

    std::vector<BackgroundOption> customEntries;
    if (fs::exists(customDir, ec) && fs::is_directory(customDir, ec)) {
        for (const auto& entry : fs::directory_iterator(customDir, ec)) {
            if (!entry.is_regular_file(ec)) {
                continue;
            }
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(),
                           [](unsigned char c) {
                               return static_cast<char>(std::tolower(c));
                           });
            if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".bmp") {
                BackgroundOption opt;
                opt.label = entry.path().filename().string();
                opt.path = entry.path().string();
                customEntries.push_back(opt);
            }
        }
    }

    std::sort(customEntries.begin(), customEntries.end(),
              [](const BackgroundOption& a, const BackgroundOption& b) {
                  return a.label < b.label;
              });
    for (std::size_t i = 0; i < customEntries.size(); ++i) {
        bgOptions_.push_back(customEntries[i]);
    }

    bgOptions_.push_back({"Solid Obsidian (Tanpa Gambar)", ""});

    selectedBgIndex_ = 0;
    if (!previousPath.empty()) {
        for (std::size_t i = 0; i < bgOptions_.size(); ++i) {
            if (bgOptions_[i].path == previousPath) {
                selectedBgIndex_ = static_cast<int>(i);
                break;
            }
        }
    }
}

void AppUI::selectBackground(int index) {
    if (index < 0 || index >= static_cast<int>(bgOptions_.size())) {
        return;
    }
    if (bgTexture_ != nullptr) {
        SDL_DestroyTexture(bgTexture_);
        bgTexture_ = nullptr;
    }
    bgWidth_ = 0;
    bgHeight_ = 0;
    selectedBgIndex_ = index;

    if (!bgOptions_[index].path.empty()) {
        loadBackgroundTexture(bgOptions_[index].path.c_str());
    }
}

void AppUI::drawBackground(const ImVec2& displaySize) {
    ImDrawList* bgList = ImGui::GetBackgroundDrawList();

    if (bgTexture_ != nullptr && bgWidth_ > 0 && bgHeight_ > 0 &&
        displaySize.x > 0.0f && displaySize.y > 0.0f) {
        const float texAspect = static_cast<float>(bgWidth_) / static_cast<float>(bgHeight_);
        const float winAspect = displaySize.x / displaySize.y;

        ImVec2 uvMin(0.0f, 0.0f);
        ImVec2 uvMax(1.0f, 1.0f);
        if (winAspect > texAspect) {
            const float visibleH = texAspect / winAspect;
            const float offset = (1.0f - visibleH) * 0.5f;
            uvMin.y = offset;
            uvMax.y = 1.0f - offset;
        } else {
            const float visibleW = winAspect / texAspect;
            const float offset = (1.0f - visibleW) * 0.5f;
            uvMin.x = offset;
            uvMax.x = 1.0f - offset;
        }

        bgList->AddImage(reinterpret_cast<ImTextureID>(bgTexture_),
                         ImVec2(0.0f, 0.0f), displaySize, uvMin, uvMax);
    }

    // Lapisan vignette merah-hitam tipis agar background tetap terlihat jelas namun teks kontras
    const int topAlpha = static_cast<int>(bgOverlayAlpha_ * 200.0f);
    const int botAlpha = static_cast<int>(bgOverlayAlpha_ * 255.0f);
    bgList->AddRectFilledMultiColor(
        ImVec2(0.0f, 0.0f), displaySize,
        IM_COL32(18, 4, 8, topAlpha),
        IM_COL32(8, 3, 6, topAlpha),
        IM_COL32(10, 4, 6, botAlpha),
        IM_COL32(24, 5, 10, botAlpha));
}

void AppUI::setQuery(const std::string& value) {
    std::snprintf(query_, sizeof(query_), "%s", value.c_str());
}

void AppUI::performSearch() {
    const std::string rawQuery = TextUtil::trim(query_);
    const std::string lowerQuery = TextUtil::normalizeKey(rawQuery);

    if (lowerQuery == "debug invaders" || lowerQuery == "invaders" ||
        lowerQuery == "shooter" || lowerQuery == "game") {
        invadersGame_.start();
        statusMessage_ = "SECRET MINI-GAME: Debug Invaders diluncurkan!";
        suggestions_.clear();
        return;
    }

    result_ = dictionary_.lookup(rawQuery, direction_);
    hasSearched_ = true;
    statusMessage_ = result_.message;

    gimmickManager_.TriggerByKeyword(rawQuery);

    if (result_.found) {
        for (std::size_t i = 0; i < history_.size();) {
            if (history_[i].query == result_.query &&
                history_[i].direction == direction_) {
                history_.erase(history_.begin() + static_cast<std::ptrdiff_t>(i));
            } else {
                ++i;
            }
        }
        HistoryItem item;
        item.query = result_.query;
        item.direction = direction_;
        history_.insert(history_.begin(), item);
        if (history_.size() > 8) {
            history_.pop_back();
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

    drawBackground(io.DisplaySize);

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);

    ImGui::Begin("Main", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoBringToFrontOnFocus);

    drawHeader();
    ImGui::Spacing();

    float leftWidth = io.DisplaySize.x * 0.34f;
    if (leftWidth < 330.0f) {
        leftWidth = 330.0f;
    }
    if (leftWidth > 420.0f) {
        leftWidth = 420.0f;
    }

    const float footerReserve = 42.0f;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.0f, 18.0f));
    if (ImGui::BeginChild("searchPanel", ImVec2(leftWidth, -footerReserve),
                          ImGuiChildFlags_Borders)) {
        drawSearchPanel();
    }
    ImGui::EndChild();

    ImGui::SameLine(0.0f, 16.0f);

    if (ImGui::BeginChild("resultPanel", ImVec2(0.0f, -footerReserve),
                          ImGuiChildFlags_Borders)) {
        drawResultPanel();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();

    drawStatusPanel();
    drawBackgroundPopup();
    ImGui::End();

    // Render modal pop-up kejutan & animasi interaktif
    gimmickManager_.UpdateAndRender();
    invadersGame_.updateAndRender();
}

void AppUI::drawHeader() {
    const ImVec2 startPos = ImGui::GetCursorScreenPos();
    const float availWidth = ImGui::GetContentRegionAvail().x;
    const float bannerHeight = 58.0f;

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    const ImVec2 bannerMax(startPos.x + availWidth, startPos.y + bannerHeight);

    drawList->AddRectFilled(startPos, bannerMax, IM_COL32(16, 7, 10, 200), 10.0f);
    drawList->AddRect(startPos, bannerMax, IM_COL32(145, 36, 50, 95), 10.0f, 0, 1.0f);

    ImGui::SetCursorScreenPos(ImVec2(startPos.x + 20.0f, startPos.y + 15.0f));
    ImGui::BeginGroup();
    if (titleFont_ != nullptr) {
        ImGui::PushFont(titleFont_);
    }
    ImGui::TextColored(kPureWhite, "The Programmer's Nightmare");
    if (titleFont_ != nullptr) {
        ImGui::PopFont();
    }
    ImGui::SameLine(0.0f, 14.0f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
    ImGui::TextColored(kCrimsonBright, "Kamus RBT");
    ImGui::SameLine(0.0f, 10.0f);
    ImGui::TextColored(kMutedGray, "|  Strukdat B1");
    ImGui::EndGroup();

    const bool rbtOk = (validationMessage_.find("ERROR") == std::string::npos);
    const char* badgeText = rbtOk ? "RBT Valid" : "RBT Error";
    const float badgeWidth = ImGui::CalcTextSize(badgeText).x + 22.0f;
    const float bgBtnWidth = 126.0f;

    ImGui::SetCursorScreenPos(
        ImVec2(bannerMax.x - bgBtnWidth - badgeWidth - 26.0f, startPos.y + 15.0f));
    drawBadge(badgeText,
              rbtOk ? ImVec4(0.08f, 0.22f, 0.14f, 0.85f) : ImVec4(0.32f, 0.08f, 0.10f, 0.90f),
              rbtOk ? ImVec4(0.26f, 0.78f, 0.46f, 0.55f) : kCrimson,
              rbtOk ? kEmeraldOk : kCrimsonBright);

    ImGui::SetCursorScreenPos(
        ImVec2(bannerMax.x - bgBtnWidth - 16.0f, startPos.y + 14.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 5.0f));
    if (ImGui::Button("Background", ImVec2(bgBtnWidth, 30.0f))) {
        refreshBackgroundOptions();
        openBgPopup_ = true;
    }
    ImGui::PopStyleVar();

    ImGui::SetCursorScreenPos(ImVec2(startPos.x, bannerMax.y + 4.0f));
}

void AppUI::drawBackgroundPopup() {
    if (openBgPopup_) {
        ImGui::OpenPopup("Custom Background");
        openBgPopup_ = false;
    }

    const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(480.0f, 0.0f), ImGuiCond_Appearing);

    if (ImGui::BeginPopupModal("Custom Background", nullptr,
                               ImGuiWindowFlags_AlwaysAutoResize)) {
        if (headingFont_ != nullptr) {
            ImGui::PushFont(headingFont_);
        }
        ImGui::TextColored(kCrimsonBright, "PILIH CUSTOM BACKGROUND");
        if (headingFont_ != nullptr) {
            ImGui::PopFont();
        }
        ImGui::TextColored(kSoftWhite, "Folder khusus: assets/backgrounds/");
        ImGui::TextColored(kMutedGray, "Format didukung: .png, .jpg, .jpeg, .bmp");
        ImGui::Separator();
        ImGui::Spacing();

        if (ImGui::BeginChild("bgList", ImVec2(444.0f, 210.0f),
                              ImGuiChildFlags_Borders)) {
            for (std::size_t i = 0; i < bgOptions_.size(); ++i) {
                const bool isSelected = (static_cast<int>(i) == selectedBgIndex_);
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::Selectable(bgOptions_[i].label.c_str(), isSelected, 0,
                                      ImVec2(0.0f, 28.0f))) {
                    selectBackground(static_cast<int>(i));
                    statusMessage_ = "Background diubah: " + bgOptions_[i].label;
                }
                ImGui::PopID();
            }
        }
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::TextColored(kSoftWhite, "Kegelapan Overlay Background");
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::SliderFloat("##bgOverlay", &bgOverlayAlpha_, 0.0f, 0.85f, "%.2f");

        ImGui::Spacing();
        if (ImGui::Button("REFRESH FOLDER", ImVec2(170.0f, 36.0f))) {
            refreshBackgroundOptions();
            statusMessage_ = "Folder assets/backgrounds/ di-scan ulang.";
        }
        ImGui::SameLine();
        if (ImGui::Button("TUTUP", ImVec2(120.0f, 36.0f))) {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}

void AppUI::drawSearchPanel() {
    if (headingFont_ != nullptr) {
        ImGui::PushFont(headingFont_);
    }
    ImGui::TextColored(kPureWhite, "Pencarian Istilah");
    if (headingFont_ != nullptr) {
        ImGui::PopFont();
    }
    ImGui::Spacing();

    const float toggleWidth = (ImGui::GetContentRegionAvail().x - 8.0f) * 0.5f;
    const bool isIdToEn = (direction_ == Direction::IndonesianToEnglish);

    auto drawDirectionButton = [&](const char* label, bool active, Direction target) {
        ImGui::PushStyleColor(
            ImGuiCol_Button,
            active ? ImVec4(0.76f, 0.14f, 0.21f, 1.00f)
                   : ImVec4(0.10f, 0.05f, 0.07f, 0.85f));
        ImGui::PushStyleColor(
            ImGuiCol_ButtonHovered,
            active ? ImVec4(0.88f, 0.18f, 0.25f, 1.00f)
                   : ImVec4(0.18f, 0.08f, 0.11f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Text, active ? kPureWhite : kSoftWhite);

        if (ImGui::Button(label, ImVec2(toggleWidth, 34.0f))) {
            direction_ = target;
            refreshSuggestions();
        }
        ImGui::PopStyleColor(3);
    };

    drawDirectionButton("ID -> EN", isIdToEn, Direction::IndonesianToEnglish);
    ImGui::SameLine(0.0f, 8.0f);
    drawDirectionButton("EN -> ID", !isIdToEn, Direction::EnglishToIndonesian);

    ImGui::Spacing();
    ImGui::SetNextItemWidth(-1.0f);
    if (ImGui::InputTextWithHint("##query", "Ketik istilah... (cth: rekursi)",
                                 query_, sizeof(query_),
                                 ImGuiInputTextFlags_EnterReturnsTrue)) {
        performSearch();
    }

    const float actionWidth = (ImGui::GetContentRegionAvail().x - 8.0f) * 0.5f;
    if (ImGui::Button("Cari", ImVec2(actionWidth, 36.0f))) {
        performSearch();
    }
    ImGui::SameLine(0.0f, 8.0f);

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.12f, 0.06f, 0.08f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.09f, 0.12f, 0.95f));
    if (ImGui::Button("Reset", ImVec2(actionWidth, 36.0f))) {
        query_[0] = '\0';
        suggestions_.clear();
        result_ = LookupResult();
        hasSearched_ = false;
        statusMessage_ = "Pencarian direset.";
    }
    ImGui::PopStyleColor(2);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    refreshSuggestions();

    const float remainingY = ImGui::GetContentRegionAvail().y;
    const float footerHeight = 32.0f;
    const float listBudget = (remainingY - footerHeight - 64.0f);
    float suggestHeight = listBudget * 0.50f;
    if (suggestHeight < 90.0f) {
        suggestHeight = 90.0f;
    }
    float historyHeight = listBudget - suggestHeight;
    if (historyHeight < 90.0f) {
        historyHeight = 90.0f;
    }

    ImGui::TextColored(kSoftWhite, "Saran (%d)", static_cast<int>(suggestions_.size()));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f, 0.02f, 0.03f, 0.45f));
    if (ImGui::BeginChild("suggestions", ImVec2(0.0f, suggestHeight), ImGuiChildFlags_None)) {
        if (suggestions_.empty()) {
            ImGui::TextColored(kMutedGray, "Ketik huruf untuk melihat saran...");
        } else {
            for (std::size_t i = 0; i < suggestions_.size(); ++i) {
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::Selectable(suggestions_[i].c_str(), false, 0,
                                      ImVec2(0.0f, 26.0f))) {
                    setQuery(suggestions_[i]);
                    performSearch();
                    ImGui::PopID();
                    break;
                }
                ImGui::PopID();
            }
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();

    ImGui::Spacing();
    ImGui::TextColored(kSoftWhite, "Riwayat (%d)", static_cast<int>(history_.size()));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f, 0.02f, 0.03f, 0.45f));
    if (ImGui::BeginChild("history", ImVec2(0.0f, historyHeight), ImGuiChildFlags_None)) {
        if (history_.empty()) {
            ImGui::TextColored(kMutedGray, "Belum ada riwayat pencarian.");
        } else {
            for (std::size_t i = 0; i < history_.size(); ++i) {
                const std::string label = history_[i].query +
                    (history_[i].direction == Direction::IndonesianToEnglish
                         ? "  [ID->EN]" : "  [EN->ID]");
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::Selectable(label.c_str(), false, 0,
                                      ImVec2(0.0f, 26.0f))) {
                    direction_ = history_[i].direction;
                    setQuery(history_[i].query);
                    performSearch();
                    ImGui::PopID();
                    break;
                }
                ImGui::PopID();
            }
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();

    ImGui::Spacing();
    ImGui::TextColored(kMutedGray, "%d istilah tersedia di Red-Black Tree",
                       static_cast<int>(dictionary_.size()));
}

void AppUI::drawResultPanel() {
    if (!hasSearched_) {
        if (titleFont_ != nullptr) {
            ImGui::PushFont(titleFont_);
        }
        ImGui::TextColored(kPureWhite, "Kamus Informatika Red-Black Tree");
        if (titleFont_ != nullptr) {
            ImGui::PopFont();
        }
        ImGui::Spacing();
        ImGui::TextWrapped(
            "Cari istilah pemrograman Indonesia <-> Inggris dengan pencarian O(log n). "
            "Pilih salah satu contoh di bawah untuk langsung mencoba:");
        ImGui::Spacing();
        ImGui::Spacing();

        struct ExampleChip {
            const char* term;
            Direction dir;
        };
        const ExampleChip examples[] = {
            {"rekursi", Direction::IndonesianToEnglish},
            {"segmentation fault", Direction::EnglishToIndonesian},
            {"memory leak", Direction::EnglishToIndonesian},
            {"infinite loop", Direction::EnglishToIndonesian},
            {"stack overflow", Direction::EnglishToIndonesian}
        };

        const float availW = ImGui::GetContentRegionAvail().x;
        const float padX = ImGui::GetStyle().FramePadding.x * 2.0f;
        const float spacingX = ImGui::GetStyle().ItemSpacing.x;
        float rowUsed = 0.0f;

        for (std::size_t i = 0; i < sizeof(examples) / sizeof(examples[0]); ++i) {
            const float btnW = ImGui::CalcTextSize(examples[i].term).x + padX + 8.0f;
            if (i > 0 && rowUsed + spacingX + btnW <= availW) {
                ImGui::SameLine();
                rowUsed += spacingX + btnW;
            } else {
                rowUsed = btnW;
            }
            if (ImGui::Button(examples[i].term, ImVec2(btnW, 34.0f))) {
                direction_ = examples[i].dir;
                setQuery(examples[i].term);
                performSearch();
            }
        }

        ImGui::Spacing();
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::TextColored(kMutedGray,
                           "Tip: Coba cari kata rahasia seperti \"bug\", \"cookie\", "
                           "\"firewall\", atau \"debug invaders\".");
        return;
    }

    if (!result_.found) {
        if (headingFont_ != nullptr) {
            ImGui::PushFont(headingFont_);
        }
        ImGui::TextColored(kCrimsonBright, "Istilah Tidak Ditemukan");
        if (headingFont_ != nullptr) {
            ImGui::PopFont();
        }
        ImGui::Spacing();
        ImGui::TextWrapped("%s", result_.message.c_str());
        ImGui::Spacing();
        ImGui::TextColored(kMutedGray,
                           "Coba ubah arah terjemahan (ID->EN / EN->ID) atau periksa ejaan.");
        return;
    }

    drawBadge(result_.category.c_str(),
              ImVec4(0.22f, 0.06f, 0.09f, 0.90f),
              ImVec4(0.72f, 0.18f, 0.24f, 0.55f),
              kSoftWhite);
    ImGui::SameLine(0.0f, 12.0f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
    ImGui::TextColored(kMutedGray, "%s",
                       direction_ == Direction::IndonesianToEnglish
                           ? "Indonesia -> English"
                           : "English -> Indonesia");

    ImGui::Spacing();
    if (headingFont_ != nullptr) {
        ImGui::PushFont(headingFont_);
    }
    ImGui::TextColored(kSoftWhite, "%s", result_.query.c_str());
    if (headingFont_ != nullptr) {
        ImGui::PopFont();
    }

    if (titleFont_ != nullptr) {
        ImGui::PushFont(titleFont_);
    }
    ImGui::TextColored(kCrimsonBright, "%s", result_.translation.c_str());
    if (titleFont_ != nullptr) {
        ImGui::PopFont();
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::TextColored(kMutedGray, "Penjelasan");
    ImGui::Spacing();
    ImGui::TextWrapped("%s", result_.description.c_str());

    ImGui::Spacing();
    ImGui::Spacing();

    const char* toggleLabel = showVisualizer_ ? "Sembunyikan Red-Black Tree"
                                              : "Lihat Red-Black Tree";
    if (ImGui::Button(toggleLabel, ImVec2(250.0f, 36.0f))) {
        showVisualizer_ = !showVisualizer_;
    }

    if (showVisualizer_) {
        drawVisualizer();
    }
}

void AppUI::drawStatusPanel() {
    ImGui::Spacing();
    ImGui::TextColored(kSoftWhite, "%s", statusMessage_.c_str());

    const char* rightHint = "Strukdat B1  |  Esc untuk keluar";
    const float rightWidth = ImGui::CalcTextSize(rightHint).x;
    const float availRight = ImGui::GetWindowWidth() - rightWidth - 20.0f;
    if (availRight > ImGui::GetCursorPosX() + 16.0f) {
        ImGui::SameLine(availRight);
        ImGui::TextColored(kMutedGray, "%s", rightHint);
    }
}

void AppUI::drawVisualizer() {
    ImGui::Spacing();
    if (headingFont_ != nullptr) {
        ImGui::PushFont(headingFont_);
    }
    ImGui::TextColored(kCrimsonBright, "RED-BLACK TREE VISUALIZER");
    if (headingFont_ != nullptr) {
        ImGui::PopFont();
    }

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

    ImFont* nodeFont = ImGui::GetFont();
    const float nodeFontSize = 14.0f;
    const float minColumnWidth = 92.0f;
    const float levelHeight = 62.0f;

    const ImVec2 available = ImGui::GetContentRegionAvail();
    float columnWidth = (available.x - 24.0f) / static_cast<float>(sortedKeys.size());
    if (columnWidth < minColumnWidth) {
        columnWidth = minColumnWidth;
    }

    const float canvasWidth = std::max(
        available.x - 16.0f,
        static_cast<float>(sortedKeys.size()) * columnWidth + 24.0f);

    std::vector<VisualNode> positions(nodes.size());
    float maxY = 70.0f;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const int column = indexOf(sortedKeys, nodes[i].key);
        positions[i].x = 12.0f + (static_cast<float>(column) + 0.5f) * columnWidth;
        positions[i].y = 26.0f + static_cast<float>(nodes[i].depth) * levelHeight;
        if (positions[i].y + 34.0f > maxY) {
            maxY = positions[i].y + 34.0f;
        }
    }

    float childHeight = available.y - 32.0f;
    if (childHeight < 220.0f) {
        childHeight = 220.0f;
    }

    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f, 0.02f, 0.03f, 0.92f));
    if (ImGui::BeginChild("rbtCanvas", ImVec2(0.0f, childHeight),
                          ImGuiChildFlags_Borders,
                          ImGuiWindowFlags_HorizontalScrollbar)) {
        const ImVec2 origin = ImGui::GetCursorScreenPos();
        ImGui::Dummy(ImVec2(canvasWidth, maxY + 12.0f));
        ImDrawList* drawList = ImGui::GetWindowDrawList();

        // Gambar garis penghubung parent -> child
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
                           origin.y + positions[parentIndex].y + 13.0f),
                    ImVec2(origin.x + positions[i].x,
                           origin.y + positions[i].y - 13.0f),
                    IM_COL32(205, 58, 72, 195), 2.0f);
            }
        }

        // Gambar setiap node Red / Black
        for (std::size_t i = 0; i < nodes.size(); ++i) {
            const ImVec2 center(origin.x + positions[i].x,
                                origin.y + positions[i].y);
            const ImVec2 textSize = nodeFont->CalcTextSizeA(
                nodeFontSize, FLT_MAX, 0.0f, nodes[i].key.c_str());
            const float boxHalfWidth = textSize.x * 0.5f + 10.0f;
            const float boxHalfHeight = 13.0f;

            const bool isMatched = hasSearched_ && result_.found &&
                                   (nodes[i].key == result_.query);

            const ImU32 fill = nodes[i].red ? IM_COL32(162, 22, 36, 255)
                                            : IM_COL32(18, 15, 20, 255);
            const ImU32 border = isMatched
                                     ? IM_COL32(255, 196, 64, 255)
                                     : (nodes[i].red ? IM_COL32(255, 86, 102, 255)
                                                     : IM_COL32(145, 132, 138, 255));

            const ImVec2 boxMin(center.x - boxHalfWidth, center.y - boxHalfHeight);
            const ImVec2 boxMax(center.x + boxHalfWidth, center.y + boxHalfHeight);

            if (isMatched) {
                drawList->AddRect(
                    ImVec2(boxMin.x - 3.0f, boxMin.y - 3.0f),
                    ImVec2(boxMax.x + 3.0f, boxMax.y + 3.0f),
                    IM_COL32(255, 196, 64, 180), 7.0f, 0, 2.2f);
            }

            drawList->AddRectFilled(boxMin, boxMax, fill, 5.0f);
            drawList->AddRect(boxMin, boxMax, border, 5.0f, 0, isMatched ? 2.2f : 1.5f);
            drawEggText(drawList,
                        ImVec2(center.x - textSize.x * 0.5f,
                               center.y - textSize.y * 0.5f),
                        IM_COL32(248, 244, 244, 255),
                        nodes[i].key.c_str(),
                        nodeFontSize);
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();

    ImGui::TextColored(kSoftWhite,
                       "Crimson = RED node  |  Obsidian = BLACK node  |  "
                       "Gold outline = Matched query  |  Scroll horizontally if wide");
}
