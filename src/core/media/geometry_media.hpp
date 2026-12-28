#pragma once

#include "core/media/media.hpp"

namespace bevel
{

class BGeometryMedia
    : public BMedia
{
public:
    void paint(BRenderContext& ctx) override;
};

} // namespace bevel
