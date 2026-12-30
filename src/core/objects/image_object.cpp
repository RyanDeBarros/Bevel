#include "core/objects/image_object.hpp"

#include "core/media/image_media.hpp"

#include <generated/locale/en.hpp>

#include <QFileInfo>

namespace bevel
{

QString BImageObject::typeName() const
{
    return en::load(en::Object::TypeName::Image);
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
    return QFileInfo(m_media.filename()).fileName();
}

} // namespace bevel
