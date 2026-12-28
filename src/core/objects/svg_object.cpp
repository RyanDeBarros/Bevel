#include "core/objects/svg_object.hpp"

#include "core/media/svg_media.hpp"

#include <QFileInfo>

namespace bevel
{

BSvgObject::BSvgObject()
{
    m_media.media = std::make_unique<BSvgMedia>();
}

void BSvgObject::paint(BRenderContext& ctx)
{
    m_media.paint(ctx);
    BObject::paint(ctx);
}

bool BSvgObject::load(QString svgFile)
{
    return svg().load(svgFile);
}

QString BSvgObject::nameImpl() const
{
    return QFileInfo(svg().filename()).fileName();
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
