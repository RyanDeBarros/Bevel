#include "core/render_context.hpp"

#include "core/math/affine_transform.hpp"

#include <QPainter>
#include <QSvgRenderer>

namespace bevel
{

struct BRenderBackend
{
    QPainter painter;

    BRenderBackend(QPaintDevice& device)
        : painter(&device)
    {
    }
};

BRenderContext::BRenderContext(QPaintDevice& device)
    : m_backend(std::make_unique<BRenderBackend>(device))
{
    m_backend->painter.translate(device.width() * 0.5, device.height() * 0.5);
}

BRenderContext::~BRenderContext() = default;

void BRenderContext::applyTransform(const BAffineTransform& transform)
{
    m_backend->painter.setWorldTransform(transform.convertMatrix(), true);
}

void BRenderContext::drawImage(const QImage& image, BVec2 pivot)
{
    m_backend->painter.drawImage(
        QPointF(-image.width() * pivot.x(), -image.height() * pivot.y()),
        image);
}

void BRenderContext::drawSvg(QSvgRenderer& graphic, QRectF bounds, BVec2 pivot)
{
    bounds.moveLeft(bounds.left() - pivot.x() * bounds.width());
    bounds.moveTop(bounds.top() - pivot.y() * bounds.height());
    graphic.render(&m_backend->painter, bounds);
}

void BRenderContext::saveState()
{
    m_backend->painter.save();
}

void BRenderContext::restoreState()
{
    m_backend->painter.restore();
}

BRenderTransaction::BRenderTransaction(BRenderContext& context)
    : m_context(&context)
{
    context.saveState();
}

BRenderTransaction::BRenderTransaction(const BRenderTransaction& o)
    : m_context(o.m_context)
{
    if (m_context)
        m_context->saveState();
}

BRenderTransaction::BRenderTransaction(BRenderTransaction&& o) noexcept
    : m_context(o.m_context)
{
    o.m_context = nullptr;
}

BRenderTransaction::~BRenderTransaction()
{
    if (m_context)
        m_context->restoreState();
}

BRenderTransaction& BRenderTransaction::operator=(const BRenderTransaction& o)
{
    if (this != &o && m_context != o.m_context)
    {
        if (m_context)
            m_context->restoreState();

        m_context = o.m_context;
        if (m_context)
            m_context->saveState();
    }

    return *this;
}

BRenderTransaction& BRenderTransaction::operator=(BRenderTransaction&& o) noexcept
{
    if (this != &o)
    {
        if (m_context)
            m_context->restoreState();

        m_context = o.m_context;
        o.m_context = nullptr;
    }

    return *this;
}

BRenderTransaction::operator bool() const
{
    return m_context != nullptr;
}

} // namespace bevel
