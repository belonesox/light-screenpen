#include "render_geometry.hpp"

#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"

#include <cmath>
#include <cstddef>
#include <numbers>
#include <utility>

RenderGeometry::RenderGeometry(std::shared_ptr<SDL_Renderer> renderer): m_renderer{std::move(renderer)} {
}

void RenderGeometry::Draw(SDL_Texture* target) {
    SDL_SetRenderTarget(m_renderer.get(), target);
    SDL_RenderGeometry(m_renderer.get(), nullptr, m_vertices.data(), static_cast<int>(m_vertices.size()),
                       m_indices.data(), static_cast<int>(m_indices.size()));
}

void RenderGeometry::RenderLine(SDL_FPoint start, SDL_FPoint end, float width, SDL_FColor color) {
    RenderSegment({.point = start, .width = width, .color = color}, {.point = end, .width = width, .color = color});
}

void RenderGeometry::RenderCircle(SDL_FPoint center, float radius, size_t cnt_points, SDL_FColor color) {
    auto step_angle = (2 * std::numbers::pi_v<float>) / static_cast<float>(cnt_points);
    size_t start_index = m_vertices.size();
    for (size_t i = 0; i < cnt_points; ++i) {
        float angle = step_angle * static_cast<float>(i);
        AddVertex({.x = center.x + std::cos(angle) * radius, .y = center.y + std::sin(angle) * radius}, color);
    }
    AddVertex(center, color);

    for (size_t i = 0; i < cnt_points; ++i) {
        size_t next = i + 1 < cnt_points ? i + 1 : 0;
        AddIndex(start_index + cnt_points);
        AddIndex(start_index + i);
        AddIndex(start_index + next);
    }
}
void RenderGeometry::RenderSegment(SegmentEndpoint start, SegmentEndpoint end) {
    SDL_FPoint dir{.x = end.point.x - start.point.x, .y = end.point.y - start.point.y};
    float scale_factor = 1 / (2 * std::hypot(dir.x, dir.y));
    SDL_FPoint width_offset{.x = -dir.y * scale_factor, .y = dir.x * scale_factor};

    size_t start_index = m_vertices.size();
    for (SegmentEndpoint endpoint: {start, end}) {
        for (SDL_FPoint offset: {width_offset, {.x = -width_offset.x, .y = -width_offset.y}}) {
            AddVertex({.x = endpoint.point.x + offset.x * endpoint.width,
                       .y = endpoint.point.y + offset.y * endpoint.width},
                      endpoint.color);
        }
    }
    for (size_t offset: {0, 1, 2, 1, 2, 3}) {
        AddIndex(start_index + offset);
    }
}

void RenderGeometry::Clear() {
    m_vertices.clear();
    m_indices.clear();
}

void RenderGeometry::AddVertex(SDL_FPoint point, SDL_FColor color) {
    m_vertices.push_back({.position = point, .color = color, .tex_coord{}});
}

void RenderGeometry::AddIndex(size_t index) {
    m_indices.push_back(static_cast<int>(index));
}
