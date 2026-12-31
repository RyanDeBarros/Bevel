#include "core/objects/rasterizer_object.hpp"

#include "core/objects/object_type.hpp"

namespace bevel
{

BObjectType BRasterizerObject::type() const
{
    return BObjectType::Rasterizer;
}

BObjectHandle BRasterizerObject::cloneImpl(BEntityPool<BObject>& pool) const
{
    // TODO copy any data?
    return pool.add<BRasterizerObject>().first;
}

void BRasterizerObject::paintImpl(BRenderContext& ctx) const
{
    // TODO
}

} // namespace bevel
