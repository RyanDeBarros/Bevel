#include "core/objects/svg_object.hpp"

#include "core/media/svg_media.hpp"

#include <generated/strings.hpp>

#include <QFileInfo>

namespace bevel
{

QString BSvgObject::typeName() const
{
    return str::load(str::Object::TypeName::Svg);
}

bool BSvgObject::load(QString svgFile)
{
    return m_media.load(svgFile);
}

void BSvgObject::paintImpl(BRenderContext& ctx)
{
    m_media.paint(ctx);
}

QString BSvgObject::nameImpl() const
{
    return QFileInfo(m_media.filename()).fileName();
}

} // namespace bevel
