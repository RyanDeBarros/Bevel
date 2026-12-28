#include "core/objects/image_object.hpp"

#include "core/media/image_media.hpp"

#include <QFileInfo>

namespace bevel
{

BImageObject::BImageObject()
{
    m_media.media = std::make_unique<BImageMedia>();
}

void BImageObject::paint(BRenderContext& ctx)
{
    m_media.paint(ctx);
    BObject::paint(ctx);
}

bool BImageObject::load(const QString& imageFile)
{
    return image().load(imageFile);
}

QString BImageObject::nameImpl() const
{
    return QFileInfo(image().filename()).fileName();
}

const BImageMedia& BImageObject::image() const
{
    return static_cast<const BImageMedia&>(*m_media.media);
}

BImageMedia& BImageObject::image()
{
    return static_cast<BImageMedia&>(*m_media.media);
}

} // namespace bevel
