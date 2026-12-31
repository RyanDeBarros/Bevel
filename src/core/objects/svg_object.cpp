#include "core/objects/svg_object.hpp"

#include "core/objects/object_type.hpp"

#include "core/media/svg_media.hpp"

#include <QFileInfo>

namespace bevel
{

BObjectType BSvgObject::type() const
{
    return BObjectType::Svg;
}

bool BSvgObject::load(QString svgFile)
{
    return m_media.load(svgFile);
}

BObjectHandle BSvgObject::cloneImpl(BEntityPool<BObject>& pool) const
{
    auto [handle, object] = pool.add<BSvgObject>();
    object->load(m_media.filename());
    return handle;
}

void BSvgObject::paintImpl(BRenderContext& ctx) const
{
    m_media.paint(ctx);
}

QString BSvgObject::nameImpl() const
{
    QString filename = QFileInfo(m_media.filename()).fileName();
    return filename.isEmpty() ? objectTypeName(type()) : filename;
}

} // namespace bevel
