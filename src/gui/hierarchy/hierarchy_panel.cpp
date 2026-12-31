#include "gui/hierarchy/hierarchy_panel.hpp"

#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/document.hpp"

#include "core/objects/object_type.hpp"

#include <QVBoxLayout>

namespace bevel
{

BHierarchyPanel::BHierarchyPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    m_tree = new BHierarchyTreeWidget();
    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, &BHierarchyPanel::treeDoubleClicked);
    layout->addWidget(m_tree, 1);
}

BHierarchyTreeWidget* BHierarchyPanel::tree()
{
    return m_tree;
}

void BHierarchyPanel::rebuildTree(const BDocument& document)
{
    std::unordered_set<BObjectHandle> expandedObjects;

    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        buildExpandedObjectsSet(m_tree->topLevelItem(i), expandedObjects);

    std::unordered_set<BObjectHandle> selectedObjects;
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
    if (auto it = m_itemLut.find(handle); it != m_itemLut.end())
    {
        m_tree->clearSelection();
        it->second->setExpanded(true);
        it->second->setSelected(true);
        Q_EMIT objectSelected(handle);
    }
}

void BHierarchyPanel::selectObjects(const std::vector<BEntityHandle<BObject>>& handles)
{
    m_tree->clearSelection();
    
    for (BEntityHandle<BObject> handle : handles)
    {
        if (auto it = m_itemLut.find(handle); it != m_itemLut.end())
        {
            it->second->setExpanded(true);
            it->second->setSelected(true);
            Q_EMIT objectSelected(handle);
        }
    }
}

void BHierarchyPanel::addObjectToTree(
    BObjectHandle handle,
    QTreeWidgetItem* item,
    const std::unordered_set<BObjectHandle>& expandedObjects,
    const std::unordered_set<BEntityHandle<BObject>>& selectedObjects)
{
    auto& object = BObject::ref(handle);

    item->setText(0, object.name());
    item->setIcon(0, objectTypeIcon(object.type()));
    item->setData(0, m_tree->s_objectRole, QVariant::fromValue(handle));
    item->setExpanded(expandedObjects.contains(handle));
    item->setSelected(selectedObjects.contains(handle));

    m_itemLut[handle] = item;

    for (BObjectHandle child : object.children())
        addObjectToTree(child, new QTreeWidgetItem(item), expandedObjects, selectedObjects);
}

void BHierarchyPanel::buildExpandedObjectsSet(
    QTreeWidgetItem* item,
    std::unordered_set<BObjectHandle>& expandedObjects)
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
