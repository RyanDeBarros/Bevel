#include "gui/separators.hpp"

#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace bevel
{

void addSeparator(QFormLayout& layout)
{
    auto* line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    layout.addRow(line);
}

void addSeparator(QHBoxLayout& layout)
{
    auto* line = new QFrame();
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    layout.addWidget(line);
}

void addSeparator(QVBoxLayout& layout)
{
    auto* line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    layout.addWidget(line);
}

} // namespace bevel
