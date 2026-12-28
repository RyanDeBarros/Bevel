#include "core/objects/document.hpp"

namespace bevel
{

BEntityPool<BObject>& BDocument::objectPool()
{
    return m_objectPool;
}

BEntityHandle<BObject> BDocument::objectRoot() const
{
    return m_objectRoot;
}

void BDocument::setObjectRoot(BEntityHandle<BObject> object)
{
    m_objectRoot = object;
}

void BDocument::paint(BRenderContext& ctx) const
{
    if (auto ptr = BObject::ptr(m_objectRoot))
        ptr->paint(ctx);
}

} // namespace bevel
