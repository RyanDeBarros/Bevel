#pragma once

#include <memory>

namespace bevel
{

class BObject;

class BDocument
{
    std::unique_ptr<BObject> m_root;
};

} // namespace bevel
