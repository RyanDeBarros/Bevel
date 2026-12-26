#pragma once

#include "core/entity.hpp"

namespace bevel
{

class BModifier
    : public BEntity<BModifier>
{
public:
    virtual ~BModifier() = default;
};

} // namespace bevel
