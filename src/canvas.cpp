#include "canvas.hpp"
#include "error.hpp"
#include "render_geometry.hpp"

#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"

#include <algorithm>
#include <map>
#include <memory>

FigureBase::FigureBase(std::shared_ptr<SDL_Renderer> renderer): m_renderer{std::move(renderer)} {
}

void FigureBase::HandleEvent(SDL_Event event) {
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        m_drawing = true;
        StartDrawing({event.button.x, event.button.y});
    }
    if (event.type == SDL_EVENT_MOUSE_MOTION && m_drawing) {
        HandleMouseMovement(event.motion);
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) {
        StopDrawing();
    }
    UpdateWidth(event);
    UpdateColor(event);
}

void FigureBase::StopDrawing() noexcept {
    m_drawing = false;
}

bool FigureBase::IsDrawing() const noexcept {
    return m_drawing;
}

void FigureBase::UpdateWidth(SDL_Event event) {
    if (event.type == SDL_EVENT_MOUSE_WHEEL) {
        m_width = std::clamp(m_width + event.wheel.y, MIN_WIDTH, MAX_WIDTH);
    }
}

void FigureBase::UpdateColor(SDL_Event event) {
    static const std::map<SDL_Keycode, SDL_FColor> KEYMAP{
            {SDLK_R, COLOR_RED},     {SDLK_G, COLOR_GREEN},  {SDLK_B, COLOR_BLUE}, {SDLK_C, COLOR_CYAN},
            {SDLK_M, COLOR_MAGENTA}, {SDLK_Y, COLOR_YELLOW}, {SDLK_W, COLOR_WHITE}};
    if (event.type != SDL_EVENT_KEY_DOWN) {
        return;
    }
    auto it = KEYMAP.find(event.key.key);
    if (it == KEYMAP.end()) {
        return;
    }
    m_color = it->second;
}

Curve::Curve(std::shared_ptr<SDL_Renderer> renderer): FigureBase(std::move(renderer)), m_curve(m_renderer) {
}

void Curve::Draw(SDL_Texture* target) {
    m_curve.Draw(target);
}

void Curve::HandleMouseMovement(SDL_MouseMotionEvent event) {
    if (!IsDrawing()) {
        return;
    }
    SDL_FPoint point{event.x, event.y};
    m_curve.RenderCircle(point, m_width / 2, CIRCLE_POINTS, m_color);
    m_curve.RenderSegment(m_last_point, GetCurvePoint(point));
    m_last_point = GetCurvePoint(point);
}

void Curve::StartDrawing(SDL_FPoint start) {
    m_curve.Clear();
    m_curve.RenderCircle(start, m_width / 2, CIRCLE_POINTS, m_color);
    m_last_point = GetCurvePoint(start);
}

Curve::CurvePoint Curve::GetCurvePoint(SDL_FPoint point) {
    return {.point = point, .width = m_width, .color = m_color};
}

Rectangle::Rectangle(std::shared_ptr<SDL_Renderer> renderer): FigureBase(std::move(renderer)) {
}

void Rectangle::Draw(SDL_Texture* target) {
    SDL_SetRenderTarget(m_renderer.get(), target);

    auto [left, right] = std::minmax(m_start.x, m_current.x);
    auto [top, bottom] = std::minmax(m_start.y, m_current.y);
    float offset = m_width / 2;
    SDL_SetRenderDrawBlendMode(m_renderer.get(), SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColorFloat(m_renderer.get(), m_color.r, m_color.g, m_color.b, m_color.a);

    SDL_FRect rect{.x = left - offset, .y = top - offset, .w = right - left + m_width, .h = m_width};
    SDL_RenderFillRect(m_renderer.get(), &rect);
    rect.y = bottom - offset;
    SDL_RenderFillRect(m_renderer.get(), &rect);

    rect = {.x = left - offset, .y = top - offset, .w = m_width, .h = bottom - top + m_width};
    SDL_RenderFillRect(m_renderer.get(), &rect);
    rect.x = right - offset;
    SDL_RenderFillRect(m_renderer.get(), &rect);
}

void Rectangle::HandleMouseMovement(SDL_MouseMotionEvent event) {
    m_current = {event.x, event.y};
}

void Rectangle::StartDrawing(SDL_FPoint start) {
    m_start = m_current = start;
}

Line::Line(std::shared_ptr<SDL_Renderer> renderer): FigureBase(std::move(renderer)), m_render_geometry(m_renderer) {
}

void Line::Draw(SDL_Texture* target) {
    m_render_geometry.Clear();
    m_render_geometry.RenderLine(m_start, m_end, m_width, m_color);
    m_render_geometry.Draw(target);
}

void Line::HandleMouseMovement(SDL_MouseMotionEvent event) {
    m_end = {event.x, event.y};
}

void Line::StartDrawing(SDL_FPoint start) {
    m_start = m_end = start;
}

Canvas::Canvas(std::shared_ptr<SDL_Renderer> renderer, int width, int height)
    : m_renderer{std::move(renderer)}
    , m_old_figures{SDL_CreateTexture(m_renderer.get(), SDL_PIXELFORMAT_ABGR128_FLOAT, SDL_TEXTUREACCESS_TARGET, width,
                                      height),
                    SDL_DestroyTexture}
    , m_current_figure{&m_curve}
    , m_curve(m_renderer)
    , m_rectangle(m_renderer)
    , m_line(m_renderer) {
    if (m_old_figures == nullptr) {
        throw SDLException{};
    }
}

void Canvas::Draw(SDL_Texture* target) {
    SDL_SetRenderTarget(m_renderer.get(), target);
    SDL_SetRenderDrawBlendMode(m_renderer.get(), SDL_BLENDMODE_NONE);
    SDL_RenderTexture(m_renderer.get(), m_old_figures.get(), nullptr, nullptr);

    if (m_current_figure->IsDrawing()) {
        m_current_figure->Draw(target);
    }
}

void Canvas::HandleEvent(SDL_Event event) {
    bool was_drawing = m_current_figure->IsDrawing();
    m_current_figure->HandleEvent(event);
    if (was_drawing && !m_current_figure->IsDrawing()) {
        m_current_figure->Draw(m_old_figures.get());
    }
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_Q) {
        Clear();
    }
    UpdateFigure(event);
}

void Canvas::UpdateFigure(SDL_Event event) {
    static const std::map<SDL_Keycode, FigureBase*> KEYMAP{{SDLK_A, &m_curve},
                                                           {SDLK_X, &m_rectangle},
                                                           {SDLK_Z, &m_line}};
    if (event.type != SDL_EVENT_KEY_DOWN) {
        return;
    }
    auto it = KEYMAP.find(event.key.key);
    if (it == KEYMAP.end() || it->second == m_current_figure) {
        return;
    }
    m_current_figure->Draw(m_old_figures.get());
    m_current_figure->StopDrawing();
    m_current_figure = it->second;
}

void Canvas::Clear() {
    SDL_SetRenderDrawColor(m_renderer.get(), 0, 0, 0, 0);
    SDL_SetRenderTarget(m_renderer.get(), m_old_figures.get());
    SDL_RenderClear(m_renderer.get());
    m_current_figure->StopDrawing();
}
