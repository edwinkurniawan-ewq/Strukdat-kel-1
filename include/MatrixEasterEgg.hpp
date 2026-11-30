#pragma once

#include "EasterEgg.hpp"

// Easter Egg: hujan karakter hijau ala Matrix.
class MatrixEasterEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override;
};
