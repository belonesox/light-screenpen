#pragma once

#include "drawable.hpp"
#include "event_handler.hpp"

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

#include <memory>
#include <utility>
#include <vector>

class Window {
public:
    explicit Window(SDL_DisplayID display);

    void Run();

    void AddObject(std::shared_ptr<IDrawable> object);
    void AddHandler(std::shared_ptr<IEventHandler> handler);

    std::shared_ptr<SDL_Renderer> GetRenderer() const;
    std::pair<int, int> GetSize() const;

private:
    static std::pair<int, int> GetDisplaySize(SDL_DisplayID display);
    static SDL_Window* CreateWindow(int width, int height);
    static std::shared_ptr<SDL_Renderer> CreateRenderer(SDL_DisplayID display);

private:
    std::shared_ptr<SDL_Renderer> m_renderer;

    std::vector<std::shared_ptr<IDrawable>> m_objects;
    std::vector<std::shared_ptr<IEventHandler>> m_handlers;

    static constexpr SDL_Color BACKGROUND_COLOR = {150, 150, 150, 0};
};
