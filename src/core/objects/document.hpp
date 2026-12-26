#pragma once

#include "core/objects/object.hpp"

#include "core/entity_pool.hpp"

namespace bevel
{

class BDocument
{
    BEntityPool<BObject> m_objectPool;
    BEntityHandle<BObject> m_root;
};

} // namespace bevel
