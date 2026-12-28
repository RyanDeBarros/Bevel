#pragma once

#include <QWidget>

namespace bevel
{

class BViewport;

class BViewportPanel
    : public QWidget
{
public:
    explicit BViewportPanel(QWidget* parent = nullptr);

    BViewport& viewport();

private:
    BViewport* m_viewport = nullptr;
};

} // namespace bevel
