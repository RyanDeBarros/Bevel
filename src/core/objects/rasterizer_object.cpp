#include "core/objects/rasterizer_object.hpp"

#include "core/objects/object_type.hpp"

namespace bevel
{

BObjectType BRasterizerObject::type() const
{
    return BObjectType::Rasterizer;
}

void BRasterizerObject::paintImpl(BRenderContext& ctx)
{
    // TODO
}

} // namespace bevel
