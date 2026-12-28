#pragma once

#include "core/math/affine_transform.hpp"

#include <memory>
#include <vector>

namespace bevel
{

class BMedia;
class BRenderContext;

struct BMediaInstance
{
    std::unique_ptr<BMedia> media;
    std::vector<BMediaInstance> children;
    BAffineTransform transform;

    void paint(BRenderContext& ctx);
};

} // namespace bevel
