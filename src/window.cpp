#include "window.hpp"
#include "drawable.hpp"
#include "error.hpp"
#include "event_handler.hpp"

#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_properties.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

#include <chrono>
#include <memory>
#include <thread>
#include <utility>

Window::Window(SDL_DisplayID display): m_renderer{CreateRenderer(display)} {
}

void Window::Run() {
    bool open = true;
    while (open) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                open = false;
                break;
            }
            for (auto& handler: m_handlers) {
                handler->HandleEvent(event);
            }
        }

        SDL_SetRenderTarget(m_renderer.get(), nullptr);
        SDL_SetRenderDrawBlendMode(m_renderer.get(), SDL_BLENDMODE_MOD);
        SDL_SetRenderDrawColor(m_renderer.get(), BACKGROUND_COLOR.r, BACKGROUND_COLOR.g, BACKGROUND_COLOR.b,
                               BACKGROUND_COLOR.a);
        SDL_RenderClear(m_renderer.get());

        for (auto& object: m_objects) {
            object->Draw(nullptr);
        }

        SDL_SetRenderTarget(m_renderer.get(), nullptr);
        SDL_RenderPresent(m_renderer.get());

        using namespace std::chrono_literals;
        std::this_thread::sleep_for(10ms);
    }
}

void Window::AddObject(std::shared_ptr<IDrawable> object) {
    m_objects.push_back(std::move(object));
}

void Window::AddHandler(std::shared_ptr<IEventHandler> handler) {
    m_handlers.push_back(std::move(handler));
}

std::shared_ptr<SDL_Renderer> Window::GetRenderer() const {
    return m_renderer;
}

std::pair<int, int> Window::GetSize() const {
    SDL_Window* window = SDL_GetRenderWindow(m_renderer.get());
    if (window == nullptr) {
        throw SDLException{};
    }
    int width;
    int height;
    if (!SDL_GetWindowSize(window, &width, &height)) {
        throw SDLException{};
    }
    return {width, height};
}

std::pair<int, int> Window::GetDisplaySize(SDL_DisplayID display) {
    SDL_Rect bounds;
    if (!SDL_GetDisplayBounds(display, &bounds)) {
        throw SDLException{};
    }
    return {bounds.w, bounds.h};
}

SDL_Window* Window::CreateWindow(int width, int height) {
    SDL_PropertiesID props = SDL_CreateProperties();
    if (props == 0) {
        throw SDLException{};
    }

    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Light Screenpen");
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_TRANSPARENT_BOOLEAN, true);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, false);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_ALWAYS_ON_TOP_BOOLEAN, true);

    SDL_Window* window = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);

    if (window == nullptr) {
        throw SDLException{};
    }
    return window;
}

std::shared_ptr<SDL_Renderer> Window::CreateRenderer(SDL_DisplayID display) {
    auto [width, height] = GetDisplaySize(display);
    SDL_Window* window = CreateWindow(width, height);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr) {
        throw SDLException{};
    }
    return {renderer, [window](SDL_Renderer* renderer) {
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
            }};
}
