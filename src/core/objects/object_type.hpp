#pragma once

#include "core/gc/handle.hpp"

class QIcon;
class QString;

namespace bevel
{

class BObject;

enum class BObjectType
{
    None,
    Default,
    Image,
    Svg,
    Rasterizer,
};

extern QIcon objectTypeIcon(BObjectType type);
extern QString objectTypeName(BObjectType type);
extern QString objectTypeDescription(BObjectType type);

} // namespace bevel
