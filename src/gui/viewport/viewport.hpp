#pragma once

#include "gui/viewport/camera.hpp"

#include "core/media/media_instance.hpp"

#include "core/file_kind.hpp"

#include <QWidget>
#include <QImage>

namespace bevel
{

class BDocument;

class BViewport
    : public QWidget
{
    Q_OBJECT;

public:
    explicit BViewport(QWidget* parent = nullptr);

Q_SIGNALS:
    void fileDropped(BFileKind kind, const QString& file);

public:
    void followDocument(const BDocument& document);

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
    const BDocument* m_document = nullptr;
};

} // namespace bevel
