#pragma once

#include "SDL3/SDL_events.h"

class IEventHandler {
public:
    virtual ~IEventHandler() = default;

    virtual void HandleEvent(SDL_Event event) = 0;
};
