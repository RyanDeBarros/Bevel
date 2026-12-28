#include "gui/viewport/viewport.hpp"

#include "core/media/image_media.hpp"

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

void BViewport::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    BRenderContext ctx(*this);
    ctx.applyTransform(m_camera.transform());

    m_media.paint(ctx);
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
        auto image = std::make_unique<BImageMedia>();
        image->load(file);
        m_media.media = std::move(image);
        update();
    }
}

} // namespace bevel
