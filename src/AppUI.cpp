#include "AppUI.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdio>

#include "EggDrawUtil.hpp"
#include "TextUtil.hpp"

namespace {

const ImVec4 kGreen(0.10f, 1.00f, 0.35f, 1.00f);
const ImVec4 kDimGreen(0.35f, 0.70f, 0.45f, 1.00f);
const ImVec4 kRed(1.00f, 0.32f, 0.35f, 1.00f);
const ImVec4 kAmber(1.00f, 0.78f, 0.25f, 1.00f);

// Sisipan manual supaya urutan inorder RBT bisa dipakai untuk layout visual.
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
      statusMessage_(initialMessage) {
    query_[0] = '\0';

    std::string reason;
    if (dictionary_.validate(reason)) {
        validationMessage_ = "RBT: 5 properties OK";
    } else {
        validationMessage_ = "RBT ERROR: " + reason;
    }
}

void AppUI::setQuery(const std::string& value) {
    std::snprintf(query_, sizeof(query_), "%s", value.c_str());
}

void AppUI::performSearch() {
    const std::string rawQuery = TextUtil::trim(query_);
    result_ = dictionary_.lookup(rawQuery, direction_);
    hasSearched_ = true;
    statusMessage_ = result_.message;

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

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);

    ImGui::Begin("Main", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoBringToFrontOnFocus);

    const ImVec2 windowPos = ImGui::GetWindowPos();
    const ImVec2 windowSize = ImGui::GetWindowSize();
    drawMatrixBackdrop(windowPos, windowSize);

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
}

void AppUI::drawMatrixBackdrop(const ImVec2& windowPos,
                               const ImVec2& windowSize) {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    if (drawList == nullptr) {
        return;
    }

    const int tick = static_cast<int>(ImGui::GetTime() * 24.0);
    const int columns = static_cast<int>(windowSize.x / 26.0f) + 1;
    const int rows = 10;
    const int wrapHeight = static_cast<int>(windowSize.y) + 60;

    for (int column = 0; column < columns; ++column) {
        const int fall = (tick + column * 43) % wrapHeight;
        for (int row = 0; row < rows; ++row) {
            const char glyph = ((row + column + tick / 8) % 3 == 0) ? 'X'
                                                                  : ((row + column) % 2 == 0 ? '0' : '1');
            const char text[2] = {glyph, '\0'};
            drawList->AddText(
                ImGui::GetFont(), 10.0f,
                ImVec2(windowPos.x + 8.0f + column * 26.0f,
                       windowPos.y + fall - 40.0f + row * 22.0f),
                IM_COL32(0, 170, 70, 24), text);
        }
    }
}

void AppUI::drawHeader() {
    ImGui::TextColored(kGreen, "THE PROGRAMMER'S NIGHTMARE  //  KAMUS RBT");
    ImGui::TextColored(kDimGreen,
                       "STRUKDAT GROUP 1 | INDONESIA <-> ENGLISH | "
                       "RED-BLACK TREE + EASTER EGG");

    int width = 0;
    int height = 0;
    if (window_ != nullptr) {
        SDL_GetWindowSize(window_, &width, &height);
        ImGui::SameLine();
        ImGui::TextDisabled("[%d x %d]", width, height);
    }
    ImGui::Separator();
}

void AppUI::drawSearchPanel() {
    ImGui::TextColored(kGreen, "// SEARCH TERMINAL");
    ImGui::Spacing();

    int directionValue = static_cast<int>(direction_);
    if (ImGui::RadioButton("ID -> EN", &directionValue, 0)) {
        direction_ = Direction::IndonesianToEnglish;
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("EN -> ID", &directionValue, 1)) {
        direction_ = Direction::EnglishToIndonesian;
    }

    ImGui::Text("MODE: %s", direction_ == Direction::IndonesianToEnglish
                                ? "Indonesia -> English"
                                : "English -> Indonesia");

    ImGui::Spacing();
    ImGui::Text("QUERY >");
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
    ImGui::TextColored(kDimGreen, "AUTOCOMPLETE (%d)",
                       static_cast<int>(suggestions_.size()));
    if (ImGui::BeginChild("suggestions", ImVec2(0.0f, 108.0f),
                          ImGuiChildFlags_Borders)) {
        if (suggestions_.empty()) {
            ImGui::TextDisabled("Type at least one character...");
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
    ImGui::TextColored(kDimGreen, "HISTORY (%d)",
                       static_cast<int>(history_.size()));
    if (ImGui::BeginChild("history", ImVec2(0.0f, 96.0f),
                          ImGuiChildFlags_Borders)) {
        if (history_.empty()) {
            ImGui::TextDisabled("No successful search yet.");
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
    ImGui::Text("TERMS LOADED: %d", static_cast<int>(dictionary_.size()));
    ImGui::TextColored(kDimGreen, "%s", validationMessage_.c_str());
}

void AppUI::drawResultPanel() {
    ImGui::TextColored(kGreen, "// TRANSLATION RESULT");
    ImGui::Separator();

    if (!hasSearched_) {
        ImGui::TextDisabled("Awaiting query. Type a term and press SEARCH.");
        ImGui::Spacing();
        ImGui::Text("Examples: segmentation fault | memory leak | rekursi");
        return;
    }

    if (!result_.found) {
        ImGui::TextColored(kRed, "[ NOT FOUND ]");
        ImGui::TextWrapped("%s", result_.message.c_str());
        ImGui::Spacing();
        ImGui::TextDisabled("Try the other direction or check the spelling.");
        return;
    }

    ImGui::TextColored(kDimGreen, "QUERY");
    ImGui::TextWrapped("%s", result_.query.c_str());
    ImGui::TextColored(kAmber, "     |\n     v");
    ImGui::TextColored(kDimGreen, "TRANSLATION");
    ImGui::TextColored(kGreen, "%s", result_.translation.c_str());

    ImGui::Spacing();
    ImGui::TextColored(kDimGreen, "CATEGORY: %s", result_.category.c_str());
    ImGui::TextColored(kDimGreen, "DESCRIPTION");
    ImGui::TextWrapped("%s", result_.description.c_str());

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextColored(kGreen, "// EASTER EGG / GIMMICK");
    if (result_.gimmick != nullptr) {
        result_.gimmick->renderUI(renderer_);
    } else {
        ImGui::TextDisabled("No gimmick attached to this term.");
    }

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
    ImGui::TextColored(kGreen, "STATUS >");
    ImGui::SameLine();
    ImGui::TextUnformatted(statusMessage_.c_str());
    ImGui::SameLine();
    ImGui::TextDisabled("| Arrows: RBT search O(log n) | Esc/close to exit");
}

void AppUI::drawVisualizer() {
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextColored(kGreen, "// RED-BLACK TREE VISUALIZER");

    const std::vector<NodeView> nodes = dictionary_.treeNodes(direction_);
    if (nodes.empty()) {
        ImGui::TextDisabled("Tree is empty.");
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

    // Hubungkan parent -> child dulu agar garis tidak menutupi kotak.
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
                IM_COL32(70, 170, 90, 190), 1.0f);
        }
    }

    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const ImVec2 center(origin.x + positions[i].x,
                            origin.y + positions[i].y);
        const float textWidth = ImGui::CalcTextSize(nodes[i].key.c_str()).x;
        const float boxHalfWidth = textWidth * 0.5f + 6.0f;

        const ImU32 fill = nodes[i].red ? IM_COL32(90, 22, 34, 255)
                                        : IM_COL32(12, 34, 20, 255);
        const ImU32 border = nodes[i].red ? IM_COL32(255, 80, 100, 255)
                                          : IM_COL32(80, 230, 110, 255);
        drawList->AddRectFilled(
            ImVec2(center.x - boxHalfWidth, center.y - 8.0f),
            ImVec2(center.x + boxHalfWidth, center.y + 10.0f), fill);
        drawList->AddRect(
            ImVec2(center.x - boxHalfWidth, center.y - 8.0f),
            ImVec2(center.x + boxHalfWidth, center.y + 10.0f), border, 2.0f);
        drawEggText(drawList,
                    ImVec2(center.x - textWidth * 0.5f, center.y - 6.0f),
                    IM_COL32(235, 245, 235, 255), nodes[i].key.c_str(), 11.0f);
    }

    ImGui::TextColored(kDimGreen,
                       "Red box = RED node | Dark box = BLACK node | "
                       "x-axis = inorder position");
}
