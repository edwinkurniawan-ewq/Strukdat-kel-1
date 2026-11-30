#include "MatrixEasterEgg.hpp"

#include "EggDrawUtil.hpp"

void MatrixEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    const EggPanel panel = beginEggPanel();
    const ImVec2 end(panel.origin.x + panel.width,
                     panel.origin.y + panel.height);
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    drawList->AddRectFilled(panel.origin, end, IM_COL32(1, 12, 4, 255));
    drawList->AddRect(panel.origin, end, IM_COL32(0, 150, 50, 255), 1.0f);

    const double time = ImGui::GetTime();
    const int columns = static_cast<int>(panel.width / 22.0f) + 1;
    const int rows = 9;

    for (int column = 0; column < columns; ++column) {
        const float x = panel.origin.x + 8.0f + column * 22.0f;
        const float fallOffset = static_cast<float>(
            static_cast<int>(time * 38.0 + column * 19.0) %
            (static_cast<int>(panel.height) + 60));

        for (int row = 0; row < rows; ++row) {
            const float y = panel.origin.y + fallOffset - 40.0f + row * 19.0f;
            if (y < panel.origin.y + 4.0f || y > end.y - 8.0f) {
                continue;
            }

            const int glyphIndex = (row * 7 + column * 3 +
                                    static_cast<int>(time * 9.0)) % 3;
            const char glyph = (glyphIndex == 0) ? '0' :
                               (glyphIndex == 1) ? '1' : 'X';
            const char text[2] = {glyph, '\0'};
            const int alpha = 70 + row * 18;
            drawEggText(drawList, ImVec2(x, y),
                        IM_COL32(0, 255 - row * 8, 80, alpha), text, 14.0f);
        }
    }

    drawEggText(drawList, ImVec2(panel.origin.x + 12.0f,
                                 panel.origin.y + 8.0f),
                IM_COL32(120, 255, 140, 255),
                "WAKE UP, DEVELOPER...", 14.0f, panel.width - 24.0f);
    drawEggText(drawList, ImVec2(panel.origin.x + 12.0f, end.y - 24.0f),
                IM_COL32(80, 220, 100, 255),
                "Follow the white rabbit -> recursion", 12.0f,
                panel.width - 24.0f);
}
