#pragma once

namespace bevel
{

class BRenderContext;

class BMedia
{
public:
    virtual ~BMedia() = default;

    virtual void paint(BRenderContext& ctx) const = 0;
};

} // namespace bevel
