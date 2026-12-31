#pragma once

#include "core/objects/object.hpp"

namespace bevel
{

class BRasterizerObject
    : public BObject
{
public:
    using BObject::BObject;

    BObjectType type() const override;

protected:
    BObjectHandle cloneImpl(BEntityPool<BObject>& pool) const override;
    void paintImpl(BRenderContext& ctx) const override;
};

} // namespace bevel
