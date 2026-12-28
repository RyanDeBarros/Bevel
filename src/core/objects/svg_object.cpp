#include "core/objects/svg_object.hpp"

#include "core/media/svg_media.hpp"

namespace bevel
{

BSvgObject::BSvgObject()
{
    m_media.media = std::make_unique<BSvgMedia>();
}

bool BSvgObject::load(const QString& svgFile)
{
    return svg().load(svgFile);
}

void BSvgObject::paint(BRenderContext& ctx)
{
    m_media.paint(ctx);
}

const BSvgMedia& BSvgObject::svg() const
{
    return static_cast<const BSvgMedia&>(*m_media.media);
}

BSvgMedia& BSvgObject::svg()
{
    return static_cast<BSvgMedia&>(*m_media.media);
}

} // namespace bevel
