#pragma once

#include <gui/viewport/camera.hpp>

#include <QWidget>
#include <QImage>

namespace bevel
{

class BViewportPanel
    : public QWidget
{
public:
    explicit BViewportPanel(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    BCamera m_camera;

    QImage m_image;
    BAffineTransform m_imageTransform;
};

} // namespace bevel
