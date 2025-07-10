#pragma once

#include "SDL3/SDL_render.h"

class IDrawable {
public:
    virtual ~IDrawable() = default;

    virtual void Draw(SDL_Texture* target) = 0;
};
