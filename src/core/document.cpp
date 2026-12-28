#include "core/document.hpp"

#include "core/objects/image_object.hpp"
#include "core/objects/svg_object.hpp"

namespace bevel
{

BDocument::BDocument(QObject* parent)
    : QObject(parent)
{
    auto [handle, _] = m_objectPool.add<BObject>();
    m_objectRoot = handle;
}

void BDocument::fileDropped(const BFileKind kind, const QString& file)
{
    switch (kind)
    {
    case BFileKind::RasterImage:
    {
        auto [handle, object] = m_objectPool.add<BImageObject>();
        if (!object->load(file))
            return; // TODO log/notify error

        BObject::ref(m_objectRoot).addChild(handle);
        Q_EMIT updateViewport();
        break;
    }
    case BFileKind::SvgImage:
    {
        auto [handle, object] = m_objectPool.add<BSvgObject>();
        if (!object->load(file))
            return; // TODO log/notify error

        BObject::ref(m_objectRoot).addChild(handle);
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
