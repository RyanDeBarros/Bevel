#include "gui/viewport/viewport.hpp"

#include "core/render_context.hpp"

#include "core/gc/document.hpp"

#include <QMouseEvent>
#include <QWheelEvent>

namespace bevel
{

BViewport::BViewport(QWidget* parent)
    : QWidget(parent)
{
    setAcceptDrops(true);
}

void BViewport::update()
{
    QWidget::update();
}

void BViewport::update(const BDocument& document)
{
    m_document = &document;
    update();
}

void BViewport::paintEvent(QPaintEvent* event)
{
    if (m_document)
    {
        BRenderContext ctx(*this);
        ctx.applyTransform(m_camera.transform());

        for (size_t i = 0; i < m_document->objectRootCount(); ++i)
            BObject::ref(m_document->objectRootAt(i)).paint(ctx);
    }
}

void BViewport::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_camera.startPanning(convertPoint(event->position()));

        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void BViewport::mouseMoveEvent(QMouseEvent* event)
{
    if (m_camera.moveMouse(convertPoint(event->position())))
    {
        QWidget::update();
        event->accept();
        return;
    }

    QWidget::mouseMoveEvent(event);
}

void BViewport::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        if (m_camera.stopPanning())
        {
            unsetCursor();
            event->accept();
            return;
        }
    }

    QWidget::mouseReleaseEvent(event);
}

void BViewport::wheelEvent(QWheelEvent* event)
{
    if (m_camera.zoom(convertPoint(event->position()), event->angleDelta().y(), convertSize(size())))
    {
        QWidget::update();
        event->accept();
        return;
    }

    QWidget::wheelEvent(event);
}

} // namespace bevel
