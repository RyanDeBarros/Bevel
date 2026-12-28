#include "core/document.hpp"

#include "core/objects/image_object.hpp"
#include "core/objects/svg_object.hpp"

namespace bevel
{

void BDocument::fileDropped(const BFileKind kind, const QString& file)
{
    switch (kind)
    {
    case BFileKind::RasterImage:
    {
        auto [handle, object] = m_objectPool.add<BImageObject>();
        if (!object->load(file))
            return; // TODO log/notify error

        // TODO add to tree instead of setting root
        m_objectRoot = handle;
        Q_EMIT updateViewport();
        break;
    }
    case BFileKind::SvgImage:
    {
        auto [handle, object] = m_objectPool.add<BSvgObject>();
        if (!object->load(file))
            return; // TODO log/notify error

        // TODO add to tree instead of setting root
        m_objectRoot = handle;
        Q_EMIT updateViewport();
        break;
    }
    }
}

void BDocument::paint(BRenderContext& ctx) const
{
    if (auto ptr = BObject::ptr(m_objectRoot))
        ptr->paint(ctx);
}

} // namespace bevel
