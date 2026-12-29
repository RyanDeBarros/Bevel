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
}

const std::vector<BObjectHandle>& BDocument::objectRoots() const
{
    return m_objectRoots;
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

        m_objectRoots.push_back(handle);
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

        m_objectRoots.push_back(handle);
        Q_EMIT hierarchyChanged(*this);
        break;
    }
    }
}

void BDocument::paint(BRenderContext& ctx) const
{
    for (BObjectHandle root : m_objectRoots)
        BObject::ref(root).paint(ctx);
}

void BDocument::moveHandle(BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex)
{
    // TODO
}

} // namespace bevel
