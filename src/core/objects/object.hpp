#pragma once

#include "core/entity.hpp"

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

    virtual void paint(BRenderContext& ctx);
    
    QString name() const;
    void overrideName(QString name);

    void addChild(BEntityHandle<BObject> child);
    std::vector<BEntityHandle<BObject>> children() const;

protected:
    virtual QString nameImpl() const;

private:
    std::vector<BEntityHandle<BObject>> m_children;
    std::vector<BEntityHandle<BModifier>> m_modifiers;

    std::optional<QString> m_overriddenName;
};

using BObjectHandle = BEntityHandle<BObject>;

} // namespace bevel
