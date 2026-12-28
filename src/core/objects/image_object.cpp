#include "core/objects/image_object.hpp"

#include "core/media/image_media.hpp"

namespace bevel
{

BImageObject::BImageObject()
{
    m_media.media = std::make_unique<BImageMedia>();
}

void BImageObject::load(const QString& imageFile)
{
    image().load(imageFile);
}

void BImageObject::paint(BRenderContext& ctx)
{
    m_media.paint(ctx);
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
