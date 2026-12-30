#include "core/objects/image_object.hpp"

#include "core/objects/object_type.hpp"

#include "core/media/image_media.hpp"

#include <QFileInfo>

namespace bevel
{

BObjectType BImageObject::type() const
{
    return BObjectType::Image;
}

bool BImageObject::load(const QString& imageFile)
{
    return m_media.load(imageFile);
}

void BImageObject::paintImpl(BRenderContext& ctx)
{
    m_media.paint(ctx);
}

QString BImageObject::nameImpl() const
{
    QString filename = QFileInfo(m_media.filename()).fileName();
    return filename.isEmpty() ? objectTypeName(type()) : filename;
}

} // namespace bevel
