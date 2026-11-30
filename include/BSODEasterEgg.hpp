#pragma once

#include "EasterEgg.hpp"

// Easter Egg: simulasi Blue Screen of Death palsu di area gimmick.
class BSODEasterEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override;
};
