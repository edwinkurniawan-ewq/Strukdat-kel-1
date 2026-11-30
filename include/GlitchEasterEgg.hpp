#pragma once

#include "EasterEgg.hpp"

// Easter Egg: efek visual glitch/encoding error.
class GlitchEasterEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override;
};
