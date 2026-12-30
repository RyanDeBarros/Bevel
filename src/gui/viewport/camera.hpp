#pragma once

#include "core/math/affine_transform.hpp"

namespace bevel
{

class BCamera
{
public:
    const BAffineTransform& transform() const;

    void startPanning(BVec2 at);
    bool stopPanning();
    bool moveMouse(BVec2 to);

    bool zoom(BVec2 at, float by, BIVec2 viewportSize);

private:
    BAffineTransform m_transform;

    BVec2 m_lastMousePosition;
    bool m_panning = false;
};

} // namespace bevel
