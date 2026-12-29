#include "core/objects/object.hpp"

#include "core/render_context.hpp"

#include <generated/locale/en.hpp>

namespace bevel
{

void BObject::paint(BRenderContext& ctx)
{
    BRenderTransaction _(ctx);

    ctx.applyTransform(m_transform);

    paintImpl(ctx);

    for (BEntityHandle<BObject> child : m_children)
        BObject::ref(child).paint(ctx);
}

const BAffineTransform& BObject::transform() const
{
    return m_transform;
}

BAffineTransform& BObject::transform()
{
    return m_transform;
}

QString BObject::name() const
{
    return m_overriddenName ? *m_overriddenName : nameImpl();
}

void BObject::overrideName(QString name)
{
    m_overriddenName = std::move(name);
}

void BObject::addChild(BEntityHandle<BObject> child)
{
    m_children.push_back(child);
}

std::vector<BEntityHandle<BObject>> BObject::children() const
{
    return m_children;
}

void BObject::paintImpl(BRenderContext&)
{
}

QString BObject::nameImpl() const
{
    return en::load(en::Object::DefaultObjectName).arg(QString::number(handle()));
}

} // namespace bevel
