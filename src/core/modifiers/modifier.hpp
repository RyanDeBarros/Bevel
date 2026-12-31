#pragma once

#include "core/gc/entity.hpp"

namespace bevel
{

class BModifier
    : public BEntity<BModifier>
{
public:
    virtual ~BModifier() = default;
};

} // namespace bevel
