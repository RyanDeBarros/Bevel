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
    void paintImpl(BRenderContext& ctx) override;
};

} // namespace bevel
