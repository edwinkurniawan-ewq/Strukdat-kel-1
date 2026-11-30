#pragma once

#include "EasterEgg.hpp"

// Easter Egg: meme programmer "it works on my machine".
class MemeEasterEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override;
};
