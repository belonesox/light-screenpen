#pragma once

#include "drawable.hpp"
#include "event_handler.hpp"
#include "render_geometry.hpp"

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"

#include <cstddef>
#include <memory>

class FigureBase
    : public IDrawable
    , public IEventHandler {
public:
    explicit FigureBase(std::shared_ptr<SDL_Renderer> renderer);

    void HandleEvent(SDL_Event event) final;
    void StopDrawing() noexcept;

    bool IsDrawing() const noexcept;

private:
    virtual void HandleMouseMovement(SDL_MouseMotionEvent event) = 0;
    virtual void StartDrawing(SDL_FPoint start) = 0;

    void UpdateWidth(SDL_Event event);
    void UpdateColor(SDL_Event event);

protected:
    std::shared_ptr<SDL_Renderer> m_renderer;

    float m_width{DEFAULT_WIDTH};
    SDL_FColor m_color{COLOR_RED};

private:
    bool m_drawing{false};

    static constexpr float DEFAULT_WIDTH = 5;
    static constexpr float MIN_WIDTH = 1;
    static constexpr float MAX_WIDTH = 50;

    static constexpr SDL_FColor COLOR_RED = {1, 0, 0, 1};
    static constexpr SDL_FColor COLOR_GREEN = {0, 1, 0, 1};
    static constexpr SDL_FColor COLOR_BLUE = {0, 0, 1, 1};
    static constexpr SDL_FColor COLOR_CYAN = {0, 1, 1, 1};
    static constexpr SDL_FColor COLOR_MAGENTA = {1, 0, 1, 1};
    static constexpr SDL_FColor COLOR_YELLOW = {1, 1, 0, 1};
    static constexpr SDL_FColor COLOR_WHITE = {1, 1, 1, 1};
};

class Curve final: public FigureBase {
public:
    explicit Curve(std::shared_ptr<SDL_Renderer> renderer);

    void Draw(SDL_Texture* target) final;

private:
    void HandleMouseMovement(SDL_MouseMotionEvent event) final;
    void StartDrawing(SDL_FPoint start) final;

    using CurvePoint = RenderGeometry::SegmentEndpoint;
    CurvePoint GetCurvePoint(SDL_FPoint point);

private:
    CurvePoint m_last_point{};
    RenderGeometry m_curve;

    static constexpr size_t CIRCLE_POINTS = 12;
};

class Rectangle final: public FigureBase {
public:
    explicit Rectangle(std::shared_ptr<SDL_Renderer> renderer);

    void Draw(SDL_Texture* target) final;

private:
    void HandleMouseMovement(SDL_MouseMotionEvent event) final;
    void StartDrawing(SDL_FPoint start) final;

    SDL_FPoint m_start{};
    SDL_FPoint m_current{};
};

class Line final: public FigureBase {
public:
    explicit Line(std::shared_ptr<SDL_Renderer> renderer);

    void Draw(SDL_Texture* target) final;

private:
    void HandleMouseMovement(SDL_MouseMotionEvent event) final;
    void StartDrawing(SDL_FPoint start) final;

private:
    SDL_FPoint m_start{};
    SDL_FPoint m_end{};
    RenderGeometry m_render_geometry;
};

class Canvas final
    : public IDrawable
    , public IEventHandler {
public:
    Canvas(std::shared_ptr<SDL_Renderer> renderer, int width, int height);
    ~Canvas() final = default;

    void Draw(SDL_Texture* target) final;
    void HandleEvent(SDL_Event event) final;

private:
    void UpdateFigure(SDL_Event event);
    void Clear();

private:
    std::shared_ptr<SDL_Renderer> m_renderer;
    std::unique_ptr<SDL_Texture, void (*)(SDL_Texture*)> m_old_figures;

    FigureBase* m_current_figure;
    Curve m_curve;
    Rectangle m_rectangle;
    Line m_line;
};
