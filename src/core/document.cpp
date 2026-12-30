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

void BDocument::newObject()
{
    // TODO dialog to select which kind of object to create, add it to roots, then emit hierarchyChanged
}

void BDocument::newObject(BObjectHandle parent)
{
    // TODO dialog to select which kind of object to create, add it to parent, then emit hierarchyChanged
}

void BDocument::deleteObject(BEntityHandle<BObject> handle)
{
    // TODO
}

void BDocument::deleteObjectRecursive(BEntityHandle<BObject> handle)
{
    // TODO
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
    BObject& object = BObject::ref(handle);
    BObject* newParent = BObject::ptr(parentHandle);

    if (BObject* oldParent = BObject::ptr(object.parent()))
    {
        if (newParent == oldParent && newIndex == object.siblingPosition())
            return;

        object.unparent();
    }
    else
    {
        for (auto it = m_objectRoots.begin(); it != m_objectRoots.end(); ++it)
        {
            if (*it == handle)
            {
                if (!newParent && newIndex == it - m_objectRoots.begin())
                    return;

                m_objectRoots.erase(it);
                break;
            }
        }
    }

    if (newParent)
        newParent->insertChild(newIndex, handle);
    else
        m_objectRoots.insert(m_objectRoots.begin() + newIndex, handle);
}

} // namespace bevel
