#pragma once

#include "core/file_kind.hpp"

#include "core/objects/object.hpp"

#include "core/gc/entity_pool.hpp"

#include <QObject>

#include <unordered_set>

class QString;

namespace bevel
{

class BDocument
    : public QObject
{
    Q_OBJECT;

public:
    explicit BDocument(QObject* parent = nullptr);

Q_SIGNALS:
    void hierarchyChanged(BDocument&);
    void selectObject(BObjectHandle handle);
    void selectObjects(const std::vector<BObjectHandle>& handle);

public:
    const std::vector<BObjectHandle>& objectRoots();
    size_t objectRootCount() const;
    BObjectHandleC objectRootAt(size_t i) const;
    BObjectHandle objectRootAt(size_t i);

    void moveObject(BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex);

    void newObject();
    void pasteObject();

    void newObject(BObjectHandle parent);
    void copyObject(BObjectHandleC handle);
    void cutObject(BObjectHandle handle);
    void pasteObject(BObjectHandle underParent);
    void duplicateObject(BObjectHandle handle);
    void deleteObject(BObjectHandle handle);
    void deleteObjectRecursive(BObjectHandle handle);

    void copyObjects(const std::vector<BObjectHandleC>& handles);
    void cutObjects(const std::vector<BObjectHandle>& handles);
    void duplicateObjects(const std::vector<BObjectHandle>& handles);
    void deleteObjects(const std::vector<BObjectHandle>& handles);
    void deleteObjectsRecursive(const std::vector<BObjectHandle>& handles);

    void fileDropped(const BFileKind kind, const QString& file);

private:
    void addObjectToRoots(BObjectHandle handle);
    void insertObjectInRoots(size_t idx, BObjectHandle handle);
    void removeObjectFromRoots(BObjectHandle handle);

    size_t objectIndexInParent(BObjectHandleC handle) const;

    void addObjectRaw(BObjectHandle handle, BObjectHandle parent);
    void insertObjectRaw(size_t idx, BObjectHandle handle, BObjectHandle parent);
    void detachObjectRaw(BObjectHandle handle);
    void detachObjectRecursiveRaw(BObjectHandle handle);
    void deleteObjectRaw(BObjectHandle handle);
    void deleteObjectRecursiveRaw(BObjectHandle handle);

    void clearOrphans();

    BObjectHandle newObjectDialogResult();
    BObjectHandle instantiate(BObjectType type);

private:
    BEntityPool<BObject> m_objectPool;
    std::vector<BObjectHandle> m_objectRoots;
    std::unordered_map<BObjectHandleC, size_t> m_objectRootsLut;

    std::unordered_set<BObjectHandle> m_orphanedObjects;
};

} // namespace bevel
