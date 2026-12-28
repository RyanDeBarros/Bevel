#include "gui/viewport/viewport.hpp"

#include "core/document.hpp"
#include "core/render_context.hpp"

#include <QDropEvent>
#include <QMimeData>

namespace bevel
{

BViewport::BViewport(QWidget* parent)
    : QWidget(parent)
{
    setAcceptDrops(true);
}

void BViewport::followDocument(const BDocument& document)
{
    m_document = &document;
    update();
}

void BViewport::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    if (m_document)
    {
        BRenderContext ctx(*this);
        ctx.applyTransform(m_camera.transform());
        m_document->paint(ctx);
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
        update();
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
        update();
        event->accept();
        return;
    }

    QWidget::wheelEvent(event);
}

void BViewport::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasUrls())
        event->acceptProposedAction();
    else
        event->ignore();
}

void BViewport::dropEvent(QDropEvent* event)
{
    if (!event->mimeData()->hasUrls())
        return;

    QString file;
    for (const QUrl& url : event->mimeData()->urls())
    {
        if (url.isLocalFile())
        {
            file = url.toLocalFile();
            break;
        }
    }

    if (file.isEmpty())
        return;

    // TODO add support for .tif/.tiff, .webp, and .tga with Qt Image Formats module.
    if (file.endsWith(QStringLiteral(".bmp"), Qt::CaseInsensitive)
        || file.endsWith(QStringLiteral(".png"), Qt::CaseInsensitive)
        || file.endsWith(QStringLiteral(".jpg"), Qt::CaseInsensitive)
        || file.endsWith(QStringLiteral(".jpeg"), Qt::CaseInsensitive))
    {
        Q_EMIT fileDropped(BFileKind::RasterImage, file);
    }
    else if (file.endsWith(QStringLiteral(".svg"), Qt::CaseInsensitive))
    {
        Q_EMIT fileDropped(BFileKind::SvgImage, file);
    }
}

} // namespace bevel
