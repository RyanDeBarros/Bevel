#include "gui/viewport/viewport_panel.hpp"

#include "gui/viewport/viewport.hpp"

#include <QVBoxLayout>

namespace bevel
{

BViewportPanel::BViewportPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    auto* viewport = new BViewport();
    layout->addWidget(viewport);
}

} // namespace bevel
