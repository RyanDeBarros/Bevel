#include "gui/hierarchy/hierarchy_panel.hpp"

#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/gc/document.hpp"

#include "core/objects/object_type.hpp"

#include <generated/icons.hpp>
#include <generated/strings.hpp>

#include <QToolButton>
#include <QVBoxLayout>

namespace bevel
{

BHierarchyPanel::BHierarchyPanel(QWidget* parent)
    : QWidget(parent)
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

    m_tree = new BHierarchyTreeWidget();
    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, &BHierarchyPanel::treeDoubleClicked);
    connect(expandAll, &QToolButton::pressed, m_tree, &QTreeWidget::expandAll);
    connect(collapseAll, &QToolButton::pressed, m_tree, &QTreeWidget::collapseAll);
    layout->addWidget(m_tree, 1);
}

BHierarchyTreeWidget* BHierarchyPanel::tree()
{
    return m_tree;
}

void BHierarchyPanel::rebuildTree(BDocument& document)
{
    std::unordered_set<BObjectHandleC> expandedObjects;

    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        buildExpandedObjectsSet(m_tree->topLevelItem(i), expandedObjects);

    std::unordered_set<BObjectHandleC> selectedObjects;
    for (auto* item : m_tree->selectedItems())
        selectedObjects.insert(m_tree->toHandle(item));

    m_tree->clear();
    m_itemLut.clear();
    for (BObjectHandle root : document.objectRoots())
        addObjectToTree(root, new QTreeWidgetItem(m_tree), expandedObjects, selectedObjects);
}

void BHierarchyPanel::syncTreeItems()
{
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        syncTreeItem(m_tree->topLevelItem(i));
}

void BHierarchyPanel::selectObject(BEntityHandle<BObject> handle)
{
    selectObjects({ handle });
}

void BHierarchyPanel::selectObjects(const std::vector<BEntityHandle<BObject>>& handles)
{
    m_tree->clearSelection();
    
    for (BEntityHandle<BObject> handle : handles)
    {
        if (auto it = m_itemLut.find(handle); it != m_itemLut.end())
        {
            QTreeWidgetItem* expand = it->second;
            while (expand)
            {
                expand->setExpanded(true);
                expand = expand->parent();
            }

            it->second->setExpanded(true);
            it->second->setSelected(true);
            Q_EMIT objectSelected(handle);
        }
    }
}

void BHierarchyPanel::addObjectToTree(
    BObjectHandle handle,
    QTreeWidgetItem* item,
    const std::unordered_set<BObjectHandleC>& expandedObjects,
    const std::unordered_set<BEntityHandleC<BObject>>& selectedObjects)
{
    auto& object = BObject::ref(handle);

    item->setText(0, object.name());
    item->setIcon(0, objectTypeIcon(object.type()));
    m_tree->setHandle(item, handle);
    item->setExpanded(expandedObjects.contains(handle));
    item->setSelected(selectedObjects.contains(handle));

    m_itemLut[handle] = item;

    for (BObjectHandle child : object.children())
        addObjectToTree(child, new QTreeWidgetItem(item), expandedObjects, selectedObjects);
}

void BHierarchyPanel::buildExpandedObjectsSet(
    QTreeWidgetItem* item,
    std::unordered_set<BObjectHandleC>& expandedObjects)
{
    if (item->isExpanded())
        expandedObjects.insert(m_tree->toHandle(item));

    for (int i = 0; i < item->childCount(); ++i)
        buildExpandedObjectsSet(item->child(i), expandedObjects);
}

void BHierarchyPanel::syncTreeItem(QTreeWidgetItem* item)
{
    item->setText(0, BObject::ref(m_tree->toHandle(item)).name());
    for (int i = 0; i < item->childCount(); ++i)
        syncTreeItem(item->child(i));
}

void BHierarchyPanel::treeDoubleClicked(QTreeWidgetItem* item, int column)
{
    Q_EMIT objectSelected(m_tree->toHandle(item));
}

} // namespace bevel
