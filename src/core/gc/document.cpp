#include "core/gc/document.hpp"

#include "core/clipboard.hpp"

#include "core/objects/image_object.hpp"
#include "core/objects/object_type.hpp"
#include "core/objects/rasterizer_object.hpp"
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

const std::vector<BObjectHandle>& BDocument::objectRoots()
{
    return m_objectRoots;
}

size_t BDocument::objectRootCount() const
{
    return m_objectRoots.size();
}

BObjectHandleC BDocument::objectRootAt(size_t i) const
{
    return m_objectRoots[i];
}

BObjectHandle BDocument::objectRootAt(size_t i)
{
    return m_objectRoots[i];
}

void BDocument::moveObject(BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex)
{
    if (parentHandle != BObject::ref(handle).parent() || newIndex != objectIndexInParent(handle))
    {
        detachObjectRecursiveRaw(handle);
        insertObjectRaw(newIndex, handle, parentHandle);
        Q_EMIT hierarchyChanged(*this);
    }
}

void BDocument::newObject()
{
    newObject({});
}

void BDocument::pasteObject()
{
    pasteObject({});
}

void BDocument::newObject(BObjectHandle parent)
{
    if (BObjectHandle handle = newObjectDialogResult())
    {
        addObjectRaw(handle, parent);
        Q_EMIT hierarchyChanged(*this);
        Q_EMIT selectObject(handle);
    }
}

void BDocument::copyObject(BObjectHandleC handle)
{
    copyObjects({ handle });
}

void BDocument::cutObject(BObjectHandle handle)
{
    BClipboard::copyObjectList(std::vector{ handle });

    clearOrphans();
    detachObjectRecursiveRaw(handle);
    m_orphanedObjects.insert(handle);

    Q_EMIT hierarchyChanged(*this);
}

void BDocument::pasteObject(BObjectHandle underParent)
{
    std::vector<BObjectHandleC> handles;
    if (auto h = BClipboard::pasteObjectList())
        handles = std::move(*h);
    else
        return;

    std::vector<BObjectHandle> pastedHandles;
    pastedHandles.reserve(handles.size());
    for (BObjectHandleC handle : handles)
    {
        BObjectHandle pastedHandle = BObject::ref(handle).clone(m_objectPool);
        pastedHandles.push_back(pastedHandle);
        addObjectRaw(pastedHandle, underParent);
    }

    Q_EMIT hierarchyChanged(*this);
    Q_EMIT selectObjects(pastedHandles);
}

void BDocument::duplicateObject(BObjectHandle handle)
{
    BObject& object = BObject::ref(handle);
    BObjectHandle cloned = object.clone(m_objectPool);
    insertObjectRaw(objectIndexInParent(handle) + 1, cloned, object.parent());
    Q_EMIT hierarchyChanged(*this);
    Q_EMIT selectObject(cloned);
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

void BDocument::copyObjects(const std::vector<BObjectHandleC>& handles)
{
    std::vector<BObjectHandleC> copies;
    copies.reserve(handles.size());
    for (BObjectHandleC handle : handles)
    {
        BObjectHandle clone = BObject::ref(handle).clone(m_objectPool);
        m_orphanedObjects.insert(clone);
        copies.push_back(clone);
    }

    BClipboard::copyObjectList(copies);
}

void BDocument::cutObjects(const std::vector<BObjectHandle>& handles)
{
    BClipboard::copyObjectList(handles);

    clearOrphans();

    for (BObjectHandle handle : handles)
    {
        detachObjectRecursiveRaw(handle);
        m_orphanedObjects.insert(handle);
    }

    Q_EMIT hierarchyChanged(*this);
}

void BDocument::duplicateObjects(const std::vector<BObjectHandle>& handles)
{
    std::vector<BObjectHandle> clonedHandles;
    clonedHandles.reserve(handles.size());

    for (BObjectHandle handle : handles)
    {
        BObject& object = BObject::ref(handle);
        BObjectHandle cloned = object.clone(m_objectPool);
        clonedHandles.push_back(cloned);
        insertObjectRaw(objectIndexInParent(handle) + 1, cloned, object.parent());
    }

    Q_EMIT hierarchyChanged(*this);
    Q_EMIT selectObjects(clonedHandles);
}

void BDocument::deleteObjects(const std::vector<BObjectHandle>& handles)
{
    for (BObjectHandle handle : handles)
    {
        if (BObject::exists(handle))
            deleteObjectRaw(handle);
    }

    Q_EMIT hierarchyChanged(*this);
}

void BDocument::deleteObjectsRecursive(const std::vector<BObjectHandle>& handles)
{
    for (BObjectHandle handle : handles)
    {
        if (BObject::exists(handle))
            deleteObjectRecursiveRaw(handle);
    }

    Q_EMIT hierarchyChanged(*this);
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

size_t BDocument::objectIndexInParent(BObjectHandleC handle) const
{
    auto it = m_objectRootsLut.find(handle);
    return it == m_objectRootsLut.end() ? BObject::ref(handle).siblingPosition() : it->second;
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

void BDocument::detachObjectRaw(BObjectHandle handle)
{
    size_t idx = objectIndexInParent(handle);

    BObject& object = BObject::ref(handle);
    if (BObject* parent = BObject::ptr(object.parent()))
    {
        for (BObjectHandle child : object.children())
            parent->insertChild(idx++, child);
    }
    else
    {
        for (BObjectHandle child : object.children())
        {
            BObject::ref(child).unparent();
            insertObjectInRoots(idx++, child);
        }
    }

    detachObjectRecursiveRaw(handle);
}

void BDocument::detachObjectRecursiveRaw(BObjectHandle handle)
{
    BObject& object = BObject::ref(handle);
    if (BObject::exists(object.parent()))
        object.unparent();
    else
        removeObjectFromRoots(handle);
}

void BDocument::deleteObjectRaw(BObjectHandle handle)
{
    detachObjectRaw(handle);
    m_objectPool.remove(handle);
}

void BDocument::deleteObjectRecursiveRaw(BObjectHandle handle)
{
    BObject& object = BObject::ref(handle);
    std::vector<BObjectHandle> children = object.children();
    for (BObjectHandle child : children)
        deleteObjectRecursiveRaw(child);

    deleteObjectRaw(handle);
}

void BDocument::clearOrphans()
{
    for (BObjectHandle orphan : m_orphanedObjects)
        m_objectPool.remove(orphan);
    m_orphanedObjects.clear();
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

    case BObjectType::Rasterizer:
        return m_objectPool.add<BRasterizerObject>().first;

    default:
        return {};
    }
}

} // namespace bevel
