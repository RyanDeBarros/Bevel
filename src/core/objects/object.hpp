#pragma once

#include "core/gc/entity_pool.hpp"

#include "core/math/affine_transform.hpp"

#include <QString>

#include <memory>
#include <vector>

namespace bevel
{

enum class BObjectType;
class BModifier;
class BRenderContext;

class BObject
    : public BEntity<BObject>
{
public:
    virtual ~BObject() = default;

    BEntityHandle<BObject> clone(BEntityPool<BObject>& pool) const;
    void paint(BRenderContext& ctx) const;

    const BAffineTransform& transform() const;
    BAffineTransform& transform();

    QString name() const;
    void overrideName(QString name);

    bool isVisible() const;
    void setVisible(bool visible);

    virtual BObjectType type() const;

    BEntityHandleC<BObject> parent() const;
    BEntityHandle<BObject> parent();
    size_t childrenCount() const;
    BEntityHandleC<BObject> childAt(size_t i) const;
    BEntityHandle<BObject> childAt(size_t i);
    const std::vector<BEntityHandle<BObject>>& children();
    size_t siblingPosition() const;

    void addChild(BEntityHandle<BObject> child);
    void insertChild(size_t i, BEntityHandle<BObject> child);
    void clearChildren();
    void unparent();

protected:
    virtual BEntityHandle<BObject> cloneImpl(BEntityPool<BObject>& pool) const;
    virtual void paintImpl(BRenderContext& ctx) const;
    virtual QString nameImpl() const;

private:
    BEntityHandle<BObject> m_parent;
    size_t m_siblingPosition = 0;
    std::vector<BEntityHandle<BObject>> m_children;

    BAffineTransform m_transform;
    std::vector<BEntityHandle<BModifier>> m_modifiers;

    std::optional<QString> m_overriddenName;
    bool m_visible = true;
};

using BObjectHandle = BEntityHandle<BObject>;
using BObjectHandleC = BEntityHandleC<BObject>;

} // namespace bevel
