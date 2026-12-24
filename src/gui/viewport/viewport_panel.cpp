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

    if (m_image.isNull())
        return;

    QPainter painter(this);

    QSize scaledSize = m_image.size();
    scaledSize.scale(size(), Qt::KeepAspectRatio);

    QRect targetRect(
        (width() - scaledSize.width()) / 2,
        (height() - scaledSize.height()) / 2,
        scaledSize.width(),
        scaledSize.height()
    );
    painter.drawImage(targetRect, m_image);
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
