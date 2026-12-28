#include "core/media/image_media.hpp"

#include "core/render_context.hpp"

namespace bevel
{

void BImageMedia::paint(BRenderContext& ctx)
{
    if (!m_image.isNull())
        ctx.drawImage(m_image, m_pivot);
}

void BImageMedia::load(const QString& file)
{
    m_image.load(file);
}

} // namespace bevel
