#include "core/document.hpp"

#include "core/objects/image_object.hpp"
#include "core/objects/object_type.hpp"
#include "core/objects/svg_object.hpp"

#include "gui/dialogs/new_object_dialog.hpp"

#include "util/notifier.hpp"

#include <generated/strings.hpp>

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
    if (BObjectHandle handle = newObjectDialogResult())
    {
        addObjectRaw(handle, {});
        Q_EMIT hierarchyChanged(*this);
        // TODO set selected in hierarchy/inspector
    }
}

void BDocument::newObject(BObjectHandle parent)
{
    if (BObjectHandle handle = newObjectDialogResult())
    {
        addObjectRaw(handle, parent);
        Q_EMIT hierarchyChanged(*this);
        // TODO set selected in hierarchy/inspector
    }
}

void BDocument::deleteObject(BObjectHandle handle)
{
    deleteObjectRaw(handle);
    Q_EMIT hierarchyChanged(*this);
}

void BDocument::deleteObjectRecursive(BObjectHandle handle)
{
    deleteObjectRecursiveRaw(handle);
    Q_EMIT hierarchyChanged(*this);
}

void BDocument::moveObject(BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex)
{
    if (!objectIsAtLocation(handle, newIndex, parentHandle))
    {
        deleteObjectRaw(handle);
        insertObjectRaw(newIndex, handle, parentHandle);
        Q_EMIT hierarchyChanged(*this);
    }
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
                str::load(str::Document::CannotLoadFile),
                str::load(str::Document::ErrorOccurredLoadingRasterImage).arg(file));
            return;
        }

        addObjectToRoots(handle);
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
                str::load(str::Document::CannotLoadFile),
                str::load(str::Document::ErrorOccurredLoadingSvgImage).arg(file));
            return;
        }

        addObjectToRoots(handle);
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

void BDocument::addObjectToRoots(BObjectHandle handle)
{
    m_objectRootsLut[handle] = m_objectRoots.size();
    m_objectRoots.push_back(handle);
}

void BDocument::insertObjectInRoots(size_t idx, BObjectHandle handle)
{
    for (auto it = m_objectRoots.begin() + idx; it != m_objectRoots.end(); ++it)
        ++m_objectRootsLut[*it];

    m_objectRootsLut[handle] = idx;
    m_objectRoots.insert(m_objectRoots.begin() + idx, handle);
}

void BDocument::removeObjectFromRoots(BObjectHandle handle)
{
    const size_t idx = m_objectRootsLut[handle];
    m_objectRoots.erase(m_objectRoots.begin() + idx);
    m_objectRootsLut.erase(handle);

    for (auto it = m_objectRoots.begin() + idx; it != m_objectRoots.end(); ++it)
        --m_objectRootsLut[*it];
}

bool BDocument::objectIsAtLocation(BObjectHandle handle, size_t idx, BObjectHandle parent)
{
    BObject& object = BObject::ref(handle);
    if (parent == object.parent())
    {
        auto it = m_objectRootsLut.find(handle);
        if (idx == (it == m_objectRootsLut.end() ? object.siblingPosition() : it->second))
            return true;
    }

    return false;
}

void BDocument::addObjectRaw(BObjectHandle handle, BObjectHandle parent)
{
    if (BObject* newParent = BObject::ptr(parent))
        newParent->addChild(handle);
    else
        addObjectToRoots(handle);
}

void BDocument::insertObjectRaw(size_t idx, BObjectHandle handle, BObjectHandle parent)
{
    if (BObject* newParent = BObject::ptr(parent))
        newParent->insertChild(idx, handle);
    else
        insertObjectInRoots(idx, handle);
}

void BDocument::deleteObjectRaw(BObjectHandle handle)
{
    BObject& object = BObject::ref(handle);
    if (BObject::exists(object.parent()))
        object.unparent();
    else
        removeObjectFromRoots(handle);
}

void BDocument::deleteObjectRecursiveRaw(BObjectHandle handle)
{
    BObject& object = BObject::ref(handle);
    std::vector<BObjectHandle> children = object.children();
    for (BObjectHandle child : children)
        deleteObjectRecursiveRaw(child);

    deleteObjectRaw(handle);
}

BObjectHandle BDocument::newObjectDialogResult()
{
    BNewObjectDialog dialog;
    dialog.exec();
    return instantiate(dialog.selectedType());
}

BObjectHandle BDocument::instantiate(BObjectType type)
{
    switch (type)
    {
    case BObjectType::Default:
        return m_objectPool.add<BObject>().first;

    case BObjectType::Image:
        return m_objectPool.add<BImageObject>().first;

    case BObjectType::Svg:
        return m_objectPool.add<BSvgObject>().first;

    default:
        return {};
    }
}

} // namespace bevel
