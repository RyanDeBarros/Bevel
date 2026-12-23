#pragma once

#include <core/media/media.hpp>

#include <memory>
#include <vector>

namespace bevel
{

struct BMediaNode
{
    std::unique_ptr<BMedia> media;
    std::vector<BMediaNode> children;

    // TODO affine transform
};

class BMediaInstance
{
    BMediaNode m_root;
};

} // namespace bevel
