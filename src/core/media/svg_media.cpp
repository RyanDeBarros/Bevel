#include "core/media/svg_media.hpp"

#include "core/render_context.hpp"

namespace bevel
{

void BSvgMedia::paint(BRenderContext& ctx) const
{
    if (m_graphic.isValid())
        ctx.drawSvg(m_graphic, m_graphic.viewBoxF());
}

bool BSvgMedia::load(const QString& file)
{
    if (m_graphic.load(file))
    {
        m_filename = file;
        return true;
    }
    else
        return false;
}

QString BSvgMedia::filename() const
{
    return m_filename;
}

} // namespace bevel
