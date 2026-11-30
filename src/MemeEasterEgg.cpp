#include "MemeEasterEgg.hpp"

#include "EggDrawUtil.hpp"

void MemeEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    const EggPanel panel = beginEggPanel();
    const ImVec2 end(panel.origin.x + panel.width,
                     panel.origin.y + panel.height);
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    drawList->AddRectFilled(panel.origin, end, IM_COL32(18, 12, 32, 255));
    drawList->AddRect(panel.origin, end, IM_COL32(235, 185, 60, 255), 1.0f);

    // Getaran kecil supaya terasa "meme", tapi tidak mengganggu panel lain.
    const float shake = static_cast<float>(
        (static_cast<int>(ImGui::GetTime() * 14.0) % 3) - 1) * 1.5f;
    const ImVec2 base(panel.origin.x + 16.0f + shake,
                      panel.origin.y + 18.0f);

    drawEggText(drawList, base, IM_COL32(255, 215, 90, 255),
                "[ EASTER EGG: DEVELOPER DENIAL ]", 13.0f,
                panel.width - 32.0f);

    drawEggText(drawList, ImVec2(base.x, base.y + 30.0f),
                IM_COL32(255, 255, 255, 255),
                "+--------------------------------+", 15.0f);
    drawEggText(drawList, ImVec2(base.x, base.y + 50.0f),
                IM_COL32(255, 255, 255, 255),
                "| IT WORKS ON MY MACHINE         |", 15.0f);
    drawEggText(drawList, ImVec2(base.x, base.y + 70.0f),
                IM_COL32(255, 140, 140, 255),
                "| CI/CD: are you sure?           |", 13.0f);
    drawEggText(drawList, ImVec2(base.x, base.y + 90.0f),
                IM_COL32(255, 255, 255, 255),
                "+--------------------------------+", 15.0f);

    if (panel.height > 150.0f) {
        drawEggText(drawList, ImVec2(base.x + 44.0f, base.y + 112.0f),
                    IM_COL32(200, 210, 255, 255),
                    "     \\   ^__^", 13.0f);
        drawEggText(drawList, ImVec2(base.x + 44.0f, base.y + 130.0f),
                    IM_COL32(200, 210, 255, 255),
                    "      \\  (oo)\\_______", 13.0f);
    }
}
