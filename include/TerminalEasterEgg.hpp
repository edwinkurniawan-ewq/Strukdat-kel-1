#pragma once

#include "EasterEgg.hpp"

// Easter Egg: animasi terminal hacker dengan efek mengetik.
class TerminalEasterEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override;
};
