#pragma once

#include <core/math/vector.hpp>
#include <core/math/matrix.hpp>

namespace bevel
{

struct BAffineTransform
{
    BVec2 translation = { 0.f, 0.f };
    float rotation = 0.f;
    BVec2 scale = { 1.f, 1.f };

    BMat3x3 matrix() const;
    QTransform convertMatrix() const;
};

} // namespace bevel
