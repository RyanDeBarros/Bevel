#pragma once

#include "core/math/affine_transform.hpp"

#include <memory>
#include <vector>

namespace bevel
{

class BMedia;

struct BMediaNode
{
    std::unique_ptr<BMedia> media;
    std::vector<BMediaNode> children;
    BAffineTransform transform;
};

class BMediaInstance
{
    BMediaNode m_root;
};

} // namespace bevel
