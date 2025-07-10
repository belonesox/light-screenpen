#include "canvas.hpp"
#include "window.hpp"

#include "SDL3/SDL_init.h"

#include <cstdlib>
#include <memory>

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    atexit(SDL_Quit);

    Window window;

    auto [width, height] = window.GetSize();
    auto canvas = std::make_shared<Canvas>(window.GetRenderer(), width, height);
    window.AddHandler(canvas);
    window.AddObject(std::move(canvas));

    window.Run();

    return 0;
}
