#include "gui/viewport/viewport_panel.hpp"

#include "gui/viewport/viewport.hpp"

#include <QVBoxLayout>

namespace bevel
{

BViewportPanel::BViewportPanel(BDocument& document, QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    m_viewport = new BViewport(document);
    layout->addWidget(m_viewport);
}

BViewport& BViewportPanel::viewport()
{
    return *m_viewport;
}

} // namespace bevel
