#pragma once

#include "core/entity.hpp"

#include "core/math/affine_transform.hpp"

#include <QString>

#include <memory>
#include <vector>

namespace bevel
{

class BRenderContext;
class BModifier;

class BObject
    : public BEntity<BObject>
{
public:
    virtual ~BObject() = default;

    void paint(BRenderContext& ctx);

    const BAffineTransform& transform() const;
    BAffineTransform& transform();

    QString name() const;
    void overrideName(QString name);

    void addChild(BEntityHandle<BObject> child);
    std::vector<BEntityHandle<BObject>> children() const;

protected:
    virtual void paintImpl(BRenderContext& ctx);
    virtual QString nameImpl() const;

private:
    std::vector<BEntityHandle<BObject>> m_children;
    std::vector<BEntityHandle<BModifier>> m_modifiers;

    BAffineTransform m_transform;

    std::optional<QString> m_overriddenName;
};

using BObjectHandle = BEntityHandle<BObject>;

} // namespace bevel
