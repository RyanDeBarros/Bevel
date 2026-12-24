#pragma once

#include <memory>
#include <vector>

namespace bevel
{

class BRenderContext;
class BModifier;

class BObject
{
public:
    virtual ~BObject() = default;

    void 

private:
    std::vector<std::unique_ptr<BObject>> m_children;
    std::vector<std::unique_ptr<BModifier>> m_modifiers;
};

} // namespace bevel
