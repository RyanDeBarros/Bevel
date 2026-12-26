#pragma once

#include "core/entity.hpp"

namespace bevel
{

class BObject;

class BDocument
{
    BEntityHandle<BObject> m_root;
};

} // namespace bevel
