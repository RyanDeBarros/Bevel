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
    BObjectHandle objectRoot() const;

    void fileDropped(const BFileKind kind, const QString& file);
    void paint(BRenderContext& ctx) const;

private:
    BEntityPool<BObject> m_objectPool;
    BObjectHandle m_objectRoot;
};

} // namespace bevel
