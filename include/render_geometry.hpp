#pragma once

#include "drawable.hpp"

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"

#include <cstddef>
#include <memory>
#include <vector>

class RenderGeometry: public IDrawable {
public:
    explicit RenderGeometry(std::shared_ptr<SDL_Renderer> renderer);

    void Draw(SDL_Texture* target) final;

    void RenderLine(SDL_FPoint start, SDL_FPoint end, float width, SDL_FColor color);
    void RenderCircle(SDL_FPoint center, float radius, size_t cnt_points, SDL_FColor color);

    struct SegmentEndpoint {
        SDL_FPoint point;
        float width;
        SDL_FColor color;
    };
    void RenderSegment(SegmentEndpoint start, SegmentEndpoint end);

    void Clear();

private:
    void AddVertex(SDL_FPoint point, SDL_FColor color);
    void AddIndex(size_t index);

private:
    std::shared_ptr<SDL_Renderer> m_renderer;
    std::vector<SDL_Vertex> m_vertices;
    std::vector<int> m_indices;
};
