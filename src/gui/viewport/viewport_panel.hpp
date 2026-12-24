#pragma once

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

    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    QImage m_image;
};

} // namespace bevel
