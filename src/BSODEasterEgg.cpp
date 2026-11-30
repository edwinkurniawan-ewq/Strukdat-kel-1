#include "BSODEasterEgg.hpp"

#include "EggDrawUtil.hpp"

void BSODEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;  // efek digambar lewat ImGui/ImDrawList pada frame SDL ini

    const EggPanel panel = beginEggPanel();
    const ImVec2 end(panel.origin.x + panel.width,
                     panel.origin.y + panel.height);
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    drawList->AddRectFilled(panel.origin, end, IM_COL32(6, 30, 150, 255));
    drawList->AddRect(panel.origin, end, IM_COL32(140, 190, 255, 255), 1.0f);

    const ImVec2 textAt(panel.origin.x + 18.0f, panel.origin.y + 16.0f);
    drawEggText(drawList, textAt, IM_COL32(240, 245, 255, 255),
                ":(  A problem has been detected", 17.0f,
                panel.width - 36.0f);
    drawEggText(drawList, ImVec2(textAt.x, textAt.y + 30.0f),
                IM_COL32(220, 230, 255, 255),
                "The red-black tree has been corrupted.", 13.0f,
                panel.width - 36.0f);
    drawEggText(drawList, ImVec2(textAt.x, textAt.y + 52.0f),
                IM_COL32(220, 230, 255, 255),
                "*** STOP: 0x0000003B (SYSTEM_SERVICE_EXCEPTION)", 12.0f,
                panel.width - 36.0f);

    int blockY = 92;
    drawEggText(drawList, ImVec2(textAt.x, panel.origin.y + blockY),
                IM_COL32(200, 220, 255, 255),
                "Physical memory dump complete.", 12.0f,
                panel.width - 36.0f);
    blockY += 18;
    drawEggText(drawList, ImVec2(textAt.x, panel.origin.y + blockY),
                IM_COL32(200, 220, 255, 255),
                "Contact your senior developer for support.", 12.0f,
                panel.width - 36.0f);

    const bool blink = (static_cast<int>(ImGui::GetTime() * 2.0) % 2) == 0;
    if (blink) {
        drawEggText(drawList,
                    ImVec2(textAt.x, panel.origin.y + panel.height - 26.0f),
                    IM_COL32(255, 255, 255, 255),
                    "Press any key to continue ...", 12.0f,
                    panel.width - 36.0f);
    }
}
