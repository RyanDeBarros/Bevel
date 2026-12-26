#pragma once

#include "core/entity.hpp"

#include <memory>
#include <vector>

namespace bevel
{

class BRenderContext;
class BModifier;

class BObject
    : public BEntity<BObject>
{
public:
    virtual ~BObject() = default;

private:
    std::vector<BEntityHandle<BObject>> m_children;
    std::vector<BEntityHandle<BModifier>> m_modifiers;
};

} // namespace bevel
