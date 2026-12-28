#include "core/objects/object.hpp"

namespace bevel
{

void BObject::paint(BRenderContext& ctx)
{
    for (BEntityHandle<BObject> child : m_children)
        BObject::ref(child).paint(ctx);
}

void BObject::addChild(BEntityHandle<BObject> child)
{
    m_children.push_back(child);
}

} // namespace bevel
