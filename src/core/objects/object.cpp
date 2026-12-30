#include "core/objects/object.hpp"

#include "core/render_context.hpp"

#include <generated/strings.hpp>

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

QString BObject::typeName() const
{
    return str::load(str::Object::TypeName::Object);
}

BEntityHandle<BObject> BObject::parent() const
{
    return m_parent;
}

const std::vector<BEntityHandle<BObject>>& BObject::children() const
{
    return m_children;
}

size_t BObject::siblingPosition() const
{
    return m_siblingPosition;
}

void BObject::addChild(BEntityHandle<BObject> child)
{
    BObject& childObject = BObject::ref(child);
    if (childObject.m_parent != handle())
    {
        childObject.unparent();
        childObject.m_parent = handle();
    }

    childObject.m_siblingPosition = m_children.size();
    m_children.push_back(child);
}

void BObject::insertChild(size_t i, BEntityHandle<BObject> child)
{
    BObject& childObject = BObject::ref(child);
    m_children.insert(m_children.begin() + i, child);

    if (childObject.m_parent != handle())
    {
        childObject.unparent();
        childObject.m_parent = handle();
    }
    childObject.m_siblingPosition = i;

    for (size_t j = i + 1; j < m_children.size(); ++j)
    {
        BObject& childObject = BObject::ref(m_children[j]);
        ++childObject.m_siblingPosition;
    }
}

void BObject::clearChildren()
{
    for (BObjectHandle child : m_children)
    {
        BObject& childObject = BObject::ref(child);
        childObject.m_parent = {};
        childObject.m_siblingPosition = 0;
    }

    m_children.clear();
}

void BObject::unparent()
{
    if (!m_parent)
        return;

    BObject& parentObject = BObject::ref(m_parent);
    for (auto it = parentObject.m_children.begin() + m_siblingPosition + 1;
        it != parentObject.m_children.end(); ++it)
    {
        --BObject::ref(*it).m_siblingPosition;
    }

    parentObject.m_children.erase(parentObject.m_children.begin() + m_siblingPosition);
    m_parent = {};
}

void BObject::paintImpl(BRenderContext&)
{
}

QString BObject::nameImpl() const
{
    return str::load(str::Object::DefaultObjectName).arg(QString::number(handle()));
}

} // namespace bevel
