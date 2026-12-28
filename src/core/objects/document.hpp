#pragma once

#include "core/objects/object.hpp"

#include "core/entity_pool.hpp"

namespace bevel
{

class BDocument
{
public:
    BEntityPool<BObject>& objectPool();
    BEntityHandle<BObject> objectRoot() const;
    void setObjectRoot(BEntityHandle<BObject> object);

    void paint(BRenderContext& ctx) const;

private:
    BEntityPool<BObject> m_objectPool;
    BEntityHandle<BObject> m_objectRoot;
};

} // namespace bevel
