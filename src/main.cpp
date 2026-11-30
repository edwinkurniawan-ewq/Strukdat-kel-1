#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <SDL.h>
#include "../libs/imgui/imgui.h"
#include "../libs/imgui/imgui_impl_sdl2.h"
#include "../libs/imgui/imgui_impl_sdlrenderer2.h"

#include "AppUI.hpp"
#include "Dictionary.hpp"
#include "ThemeHelper.hpp"

namespace {

// Cari file data dari beberapa lokasi umum (build dir, project root, parent).
// SDL_GetBasePath mengembalikan folder executable beserta separator akhir.
std::string findDataPath() {
    std::vector<std::string> candidates;

    char* basePath = SDL_GetBasePath();
    if (basePath != nullptr) {
        candidates.push_back(std::string(basePath) + "data/dictionary.csv");
        SDL_free(basePath);
    }
    candidates.push_back("data/dictionary.csv");
    candidates.push_back("../data/dictionary.csv");

    for (std::size_t i = 0; i < candidates.size(); ++i) {
        std::ifstream probe(candidates[i].c_str());
        if (probe.good()) {
            return candidates[i];
        }
    }

    return candidates.empty() ? std::string("data/dictionary.csv")
                              : candidates[0];
}

}  // namespace

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;

    // 1. Inisialisasi SDL (dipertahankan dari template repository).
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        std::cerr << "Error SDL_Init: " << SDL_GetError() << std::endl;
        return -1;
    }

    SDL_WindowFlags windowFlags = static_cast<SDL_WindowFlags>(
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_Window* window = SDL_CreateWindow(
        "The Programmer's Nightmare - Kamus RBT (Group 1)",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1120, 720, windowFlags);
    if (!window) {
        std::cerr << "Error SDL_CreateWindow: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Error SDL_CreateRenderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // 2. Inisialisasi Dear ImGui dengan tema Grup 1 dari template.
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ThemeHelper::applyProgrammerTheme();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowPadding = ImVec2(14.0f, 12.0f);
    style.FramePadding = ImVec2(8.0f, 5.0f);
    style.ItemSpacing = ImVec2(8.0f, 6.0f);
    style.ScrollbarSize = 10.0f;

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    // 3. Backend kamus: dua Red-Black Tree + Easter Egg + UI.
    {
        Dictionary dictionary;
        std::string loadMessage;
        const std::string dataPath = findDataPath();
        if (!dictionary.load(dataPath, loadMessage)) {
            std::cerr << "Dictionary warning: " << loadMessage << std::endl;
            loadMessage = "DATA ERROR - " + loadMessage;
        }

        AppUI ui(dictionary, window, renderer, loadMessage);

        // 4. Main loop (struktur dipertahankan dari template).
        bool done = false;
        while (!done) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                ImGui_ImplSDL2_ProcessEvent(&event);
                if (event.type == SDL_QUIT) {
                    done = true;
                }
                if (event.type == SDL_WINDOWEVENT &&
                    event.window.event == SDL_WINDOWEVENT_CLOSE &&
                    event.window.windowID == SDL_GetWindowID(window)) {
                    done = true;
                }
            }

            ImGui_ImplSDLRenderer2_NewFrame();
            ImGui_ImplSDL2_NewFrame();
            ImGui::NewFrame();

            // Seluruh UI dan logika ada di AppUI (terhubung ke Dictionary).
            ui.render();

            ImGui::Render();
            SDL_SetRenderDrawColor(renderer, 5, 12, 7, 255);
            SDL_RenderClear(renderer);
            ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
            SDL_RenderPresent(renderer);
        }
    }

    // 5. Cleanup (dipertahankan dari template).
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
