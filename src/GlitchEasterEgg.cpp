#include "GlitchEasterEgg.hpp"

#include "EggDrawUtil.hpp"

void GlitchEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    const EggPanel panel = beginEggPanel();
    const ImVec2 end(panel.origin.x + panel.width,
                     panel.origin.y + panel.height);
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    drawList->AddRectFilled(panel.origin, end, IM_COL32(8, 8, 16, 255));
    drawList->AddRect(panel.origin, end, IM_COL32(255, 70, 90, 255), 1.0f);

    // Pseudo-random deterministik berdasarkan waktu: tidak butuh rand().
    const unsigned int tick = static_cast<unsigned int>(ImGui::GetTime() * 12.0);
    for (int i = 0; i < 8; ++i) {
        unsigned int seed = tick + static_cast<unsigned int>(i) * 97u;
        seed = seed * 1664525u + 1013904223u;
        const int barY = static_cast<int>(seed % static_cast<unsigned int>(
            panel.height > 24.0f ? (panel.height - 20.0f) : 20.0f));
        const float barWidth = 40.0f + static_cast<float>((seed >> 8) % 160u);
        const ImU32 color = (i % 2 == 0) ? IM_COL32(255, 40, 80, 70)
                                         : IM_COL32(0, 220, 255, 60);
        drawList->AddRectFilled(
            ImVec2(panel.origin.x + 6.0f, panel.origin.y + barY + 4.0f),
            ImVec2(panel.origin.x + 6.0f + barWidth,
                   panel.origin.y + barY + 12.0f),
            color);
    }

    const float jitter = static_cast<float>((tick % 5u) - 2u);
    drawEggText(drawList,
                ImVec2(panel.origin.x + 18.0f + jitter,
                       panel.origin.y + 24.0f),
                IM_COL32(255, 60, 90, 255), "RBT NODE DESYNC", 18.0f,
                panel.width - 36.0f);
    drawEggText(drawList,
                ImVec2(panel.origin.x + 21.0f - jitter,
                       panel.origin.y + 27.0f),
                IM_COL32(60, 230, 255, 180), "RBT NODE DESYNC", 18.0f,
                panel.width - 36.0f);

    drawEggText(drawList, ImVec2(panel.origin.x + 18.0f,
                                 panel.origin.y + 62.0f),
                IM_COL32(240, 240, 240, 255),
                "FATAL: parent pointer lost in translation", 12.0f,
                panel.width - 36.0f);
    drawEggText(drawList, ImVec2(panel.origin.x + 18.0f,
                                 panel.origin.y + 82.0f),
                IM_COL32(180, 200, 220, 255),
                "code: 0xC0FFEE   |   black-height: NaN", 12.0f,
                panel.width - 36.0f);
    drawEggText(drawList, ImVec2(panel.origin.x + 18.0f, end.y - 26.0f),
                IM_COL32(255, 120, 140, 255),
                "[ SIGNAL LOST - PRESS SEARCH TO RECONNECT ]", 11.0f,
                panel.width - 36.0f);
}
