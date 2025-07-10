#pragma once

#include "drawable.hpp"
#include "event_handler.hpp"

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_render.h"

#include <memory>
#include <utility>
#include <vector>

class Window {
public:
    Window();

    void Run();

    void AddObject(std::shared_ptr<IDrawable> object);
    void AddHandler(std::shared_ptr<IEventHandler> handler);

    std::shared_ptr<SDL_Renderer> GetRenderer() const;
    std::pair<int, int> GetSize() const;

private:
    static SDL_Window* CreateWindow();
    static std::shared_ptr<SDL_Renderer> CreateRenderer();

private:
    std::shared_ptr<SDL_Renderer> m_renderer;

    std::vector<std::shared_ptr<IDrawable>> m_objects;
    std::vector<std::shared_ptr<IEventHandler>> m_handlers;

    static constexpr int WIDTH = 1280;
    static constexpr int HEIGHT = 720;

    static constexpr SDL_Color BACKGROUND_COLOR = {150, 150, 150, 0};
};
