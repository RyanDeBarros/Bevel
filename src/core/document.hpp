#pragma once

#include "core/objects/object.hpp"

#include "core/entity_pool.hpp"
#include "core/file_kind.hpp"

#include <QObject>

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
    void hierarchyChanged(const BDocument&);

public:
    const std::vector<BObjectHandle>& objectRoots() const;

    void newObject();
    void newObject(BObjectHandle parent);
    void deleteObject(BEntityHandle<BObject> handle);
    void deleteObjectRecursive(BEntityHandle<BObject> handle);

    void fileDropped(const BFileKind kind, const QString& file);
    void paint(BRenderContext& ctx) const;

    void moveHandle(BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex);

private:
    BEntityPool<BObject> m_objectPool;
    std::vector<BObjectHandle> m_objectRoots;
};

} // namespace bevel
