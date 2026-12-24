#pragma once

#include <core/math/vector.hpp>
#include <core/math/matrix.hpp>

namespace bevel
{

struct BAffineTransform
{
    BVec2 translation;
    float rotation;
    BVec2 scale;

    BMat3x3 matrix() const;
};

} // namespace bevel
