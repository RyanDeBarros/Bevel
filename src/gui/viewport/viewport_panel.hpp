#pragma once

#include <QWidget>

namespace bevel
{

class BDocument;
class BViewport;

class BViewportPanel
    : public QWidget
{
public:
    explicit BViewportPanel(BDocument& document, QWidget* parent = nullptr);

    BViewport& viewport();

private:
    BViewport* m_viewport = nullptr;
};

} // namespace bevel
