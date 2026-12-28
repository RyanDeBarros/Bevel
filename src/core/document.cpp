#include "core/document.hpp"

#include "core/objects/image_object.hpp"
#include "core/objects/svg_object.hpp"

#include "util/notifier.hpp"

#include <generated/locale/en.hpp>

namespace bevel
{

BDocument::BDocument(QObject* parent)
    : QObject(parent)
{
    auto [handle, object] = m_objectPool.add<BObject>();
    m_objectRoot = handle;
    object->overrideName(en::load(en::Object::RootObjectName));
}

BObjectHandle BDocument::objectRoot() const
{
    return m_objectRoot;
}

void BDocument::fileDropped(const BFileKind kind, const QString& file)
{
    switch (kind)
    {
    case BFileKind::RasterImage:
    {   
        auto [handle, object] = m_objectPool.add<BImageObject>();
        if (!object->load(file))
        {
            postNotification(
                BLogLevel::Error,
                en::load(en::Document::CannotLoadFile),
                en::load(en::Document::ErrorOccurredLoadingRasterImage).arg(file));
            return;
        }

        BObject::ref(m_objectRoot).addChild(handle);
        Q_EMIT hierarchyChanged(*this);
        break;
    }
    case BFileKind::SvgImage:
    {
        auto [handle, object] = m_objectPool.add<BSvgObject>();
        if (!object->load(file))
        {
            postNotification(
                BLogLevel::Error,
                en::load(en::Document::CannotLoadFile),
                en::load(en::Document::ErrorOccurredLoadingSvgImage).arg(file));
            return;
        }

        BObject::ref(m_objectRoot).addChild(handle);
        Q_EMIT hierarchyChanged(*this);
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
