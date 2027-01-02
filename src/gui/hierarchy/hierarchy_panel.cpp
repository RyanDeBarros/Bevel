#include "gui/hierarchy/hierarchy_panel.hpp"

#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/gc/document.hpp"

#include <generated/icons.hpp>
#include <generated/strings.hpp>

#include <QToolButton>
#include <QVBoxLayout>

#include <stack>

namespace bevel
{

BHierarchyPanel::BHierarchyPanel(BDocument& document, QWidget* parent)
    : QWidget(parent)
    , m_document(document)
{
    auto* layout = new QVBoxLayout(this);

    auto* controlsLayout = new QHBoxLayout();
    layout->addLayout(controlsLayout);

    auto* expandAll = new QToolButton();
    expandAll->setIcon(icons::load(icons::ExpandAll));
    expandAll->setToolTip(str::load(str::Hierarchy::ExpandAll));
    controlsLayout->addWidget(expandAll);

    auto* collapseAll = new QToolButton();
    collapseAll->setIcon(icons::load(icons::CollapseAll));
    collapseAll->setToolTip(str::load(str::Hierarchy::CollapseAll));
    controlsLayout->addWidget(collapseAll);

    controlsLayout->addStretch();

    m_tree = new BHierarchyTreeWidget(m_document);
    connect(expandAll, &QToolButton::pressed, m_tree, &QTreeWidget::expandAll);
    connect(collapseAll, &QToolButton::pressed, m_tree, &QTreeWidget::collapseAll);
    layout->addWidget(m_tree, 1);
}

BHierarchyTreeWidget* BHierarchyPanel::tree()
{
    return m_tree;
}

} // namespace bevel
