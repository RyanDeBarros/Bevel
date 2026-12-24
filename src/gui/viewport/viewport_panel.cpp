#include <gui/viewport/viewport_panel.hpp>

#include <QDropEvent>
#include <QMimeData>
#include <QPainter>

namespace bevel
{

BViewportPanel::BViewportPanel(QWidget* parent)
    : QWidget(parent)
{
    setAcceptDrops(true);
}

void BViewportPanel::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    // TODO BRenderContext should accept BMat3x3 instead of QTransform and convert internally

    QPainter painter(this);
    painter.translate(width() * 0.5, height() * 0.5);
    painter.setWorldTransform(m_camera.convertTransform(), true);

    if (!m_image.isNull())
    {
        painter.save();
        painter.setWorldTransform(m_imageTransform.convertMatrix(), true);
        BVec2 offset{ -m_image.width() * 0.5f, -m_image.height() * 0.5f };
        painter.setWorldTransform(convertTransform(translationMatrix3x3(offset)), true);
        painter.drawImage(QPointF(0.f, 0.f), m_image);
        painter.restore();
    }
}

void BViewportPanel::mousePressEvent(QMouseEvent* event)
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

void BViewportPanel::mouseMoveEvent(QMouseEvent* event)
{
    if (m_camera.moveMouse(convertPoint(event->position())))
    {
        update();
        event->accept();
        return;
    }

    QWidget::mouseMoveEvent(event);
}

void BViewportPanel::mouseReleaseEvent(QMouseEvent* event)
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

void BViewportPanel::wheelEvent(QWheelEvent* event)
{
    if (m_camera.zoom(convertPoint(event->position()), event->angleDelta().y(), convertSize(size())))
    {
        update();
        event->accept();
        return;
    }

    QWidget::wheelEvent(event);
}

void BViewportPanel::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasUrls())
        event->acceptProposedAction();
    else
        event->ignore();
}

void BViewportPanel::dropEvent(QDropEvent* event)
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
        m_image.load(file);
        update();
    }
}

} // namespace bevel
