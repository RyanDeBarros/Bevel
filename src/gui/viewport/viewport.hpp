#pragma once

#include "gui/viewport/camera.hpp"

#include "core/media/media_instance.hpp"

#include <QWidget>
#include <QImage>

namespace bevel
{

class BViewport
    : public QWidget
{
public:
    explicit BViewport(QWidget* parent = nullptr);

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

    BMediaInstance m_media;
};

} // namespace bevel
