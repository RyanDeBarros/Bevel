#include "core/objects/object_type.hpp"

#include <generated/strings.hpp>
#include <generated/icons.hpp>

#include <QIcon>
#include <QString>

#include <stdexcept>

namespace bevel
{

QIcon objectTypeIcon(BObjectType type)
{
    switch (type)
    {
    case BObjectType::Default:
        return icons::load(icons::Object::Default);

    case BObjectType::Image:
        return icons::load(icons::Object::Image);

    case BObjectType::Svg:
        return icons::load(icons::Object::Svg);

    case BObjectType::Rasterizer:
        return icons::load(icons::Object::Rasterizer);

    default:
        throw std::runtime_error("Unrecognized object type");
    }
}

QString objectTypeName(BObjectType type)
{
    switch (type)
    {
    case BObjectType::Default:
        return str::load(str::Object::TypeName::Default);

    case BObjectType::Image:
        return str::load(str::Object::TypeName::Image);

    case BObjectType::Svg:
        return str::load(str::Object::TypeName::Svg);

    case BObjectType::Rasterizer:
        return str::load(str::Object::TypeName::Rasterizer);

    default:
        throw std::runtime_error("Unrecognized object type");
    }
}

QString objectTypeDescription(BObjectType type)
{
    switch (type)
    {
    case BObjectType::Default:
        return str::load(str::Object::TypeDescription::Default);

    case BObjectType::Image:
        return str::load(str::Object::TypeDescription::Image);

    case BObjectType::Svg:
        return str::load(str::Object::TypeDescription::Svg);

    case BObjectType::Rasterizer:
        return str::load(str::Object::TypeDescription::Rasterizer);

    default:
        throw std::runtime_error("Unrecognized object type");
    }
}

} // namespace bevel
