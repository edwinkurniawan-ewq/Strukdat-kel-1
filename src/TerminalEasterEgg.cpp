#include "TerminalEasterEgg.hpp"

#include "EggDrawUtil.hpp"

void TerminalEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    const EggPanel panel = beginEggPanel();
    const ImVec2 end(panel.origin.x + panel.width,
                     panel.origin.y + panel.height);
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    drawList->AddRectFilled(panel.origin, end, IM_COL32(3, 10, 6, 255));
    drawList->AddRect(panel.origin, end, IM_COL32(0, 190, 70, 255), 1.0f);

    static const char* kLines[] = {
        "> initializing breach protocol ...",
        "> scanning red-black tree ......... OK",
        "> black-height check .............. PASS",
        "> injecting gimmick payload ....... DONE",
        "> ACCESS GRANTED // no bugs here"
    };
    const int lineCount = static_cast<int>(sizeof(kLines) / sizeof(kLines[0]));
    const int totalCharacters = static_cast<int>(ImGui::GetTime() * 24.0);

    int consumed = 0;
    int visibleLines = 0;
    for (int i = 0; i < lineCount; ++i) {
        const char* line = kLines[i];
        int lineLength = 0;
        while (line[lineLength] != '\0') {
            ++lineLength;
        }

        const int remaining = totalCharacters - consumed;
        if (remaining <= 0) {
            break;
        }
        const int shown = (remaining < lineLength) ? remaining : lineLength;

        char buffer[96];
        int index = 0;
        while (index < shown && index < static_cast<int>(sizeof(buffer)) - 1) {
            buffer[index] = line[index];
            ++index;
        }
        buffer[index] = '\0';

        drawEggText(drawList,
                    ImVec2(panel.origin.x + 16.0f,
                           panel.origin.y + 16.0f + i * 22.0f),
                    IM_COL32(90, 255, 130, 255), buffer, 13.0f,
                    panel.width - 32.0f);

        consumed += lineLength;
        ++visibleLines;
    }

    const bool blink = (static_cast<int>(ImGui::GetTime() * 2.0) % 2) == 0;
    if (blink && visibleLines > 0) {
        drawEggText(drawList,
                    ImVec2(panel.origin.x + 16.0f,
                           panel.origin.y + 16.0f + visibleLines * 22.0f),
                    IM_COL32(90, 255, 130, 255), "_", 14.0f);
    }
}
