#include "core/media/image_media.hpp"

#include "core/render_context.hpp"

namespace bevel
{

void BImageMedia::paint(BRenderContext& ctx) const
{
    if (!m_image.isNull())
        ctx.drawImage(m_image, m_pivot);
}

bool BImageMedia::load(const QString& file)
{
    if (m_image.load(file))
    {
        m_filename = file;
        return true;
    }
    else
        return false;
}

QString BImageMedia::filename() const
{
    return m_filename;
}

} // namespace bevel
