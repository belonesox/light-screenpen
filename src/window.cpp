#include "window.hpp"
#include "drawable.hpp"
#include "error.hpp"
#include "event_handler.hpp"

#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_properties.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

#include <memory>
#include <thread>
#include <utility>

Window::Window(): m_renderer{CreateRenderer()} {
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

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
std::pair<int, int> Window::GetSize() const {
    return {WIDTH, HEIGHT};
}

SDL_Window* Window::CreateWindow() {
    SDL_PropertiesID props = SDL_CreateProperties();
    if (props == 0) {
        throw SDLException{};
    }

    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Light Screenpen");
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, WIDTH);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, HEIGHT);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_TRANSPARENT_BOOLEAN, true);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, false);

    SDL_Window* window = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);

    if (window == nullptr) {
        throw SDLException{};
    }
    return window;
}

std::shared_ptr<SDL_Renderer> Window::CreateRenderer() {
    SDL_Window* window = CreateWindow();
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr) {
        throw SDLException{};
    }
    return {renderer, [window](SDL_Renderer* renderer) {
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
            }};
}
