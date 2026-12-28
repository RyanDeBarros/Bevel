#include "core/media/svg_media.hpp"

#include "core/render_context.hpp"

namespace bevel
{

void BSvgMedia::paint(BRenderContext& ctx)
{
    if (m_graphic.isValid())
        ctx.drawSvg(m_graphic, m_graphic.viewBoxF());
}

bool BSvgMedia::load(const QString& file)
{
    return m_graphic.load(file);
}

} // namespace bevel
