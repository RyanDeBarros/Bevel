#include "gui/hierarchy/hierarchy_panel.hpp"

#include "core/document.hpp"

#include <QTreeWidget>
#include <QVBoxLayout>

namespace bevel
{

static const auto s_ObjectRole = Qt::UserRole;

BHierarchyPanel::BHierarchyPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    m_tree = new QTreeWidget();
    layout->addWidget(m_tree, 1);

    m_tree->setExpandsOnDoubleClick(false);
    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, &BHierarchyPanel::treeDoubleClicked);
}

void BHierarchyPanel::rebuildTree(const BDocument& document)
{
    std::unordered_set<BObjectHandle> expandedObjects;

    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        buildExpandedObjectsSet(m_tree->topLevelItem(i), expandedObjects);

    std::unordered_set<BObjectHandle> selectedObjects;
    for (auto* item : m_tree->selectedItems())
    {
        const auto handle = item->data(0, s_ObjectRole).value<BObjectHandle>();
        selectedObjects.insert(handle);
    }

    m_tree->clear();
    addObjectToTree(document.objectRoot(), new QTreeWidgetItem(m_tree), expandedObjects, selectedObjects);
}

void BHierarchyPanel::syncTreeItems()
{
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        syncTreeItem(m_tree->topLevelItem(i));
}

void BHierarchyPanel::addObjectToTree(
    BObjectHandle handle,
    QTreeWidgetItem* item,
    const std::unordered_set<BObjectHandle>& expandedObjects,
    const std::unordered_set<BEntityHandle<BObject>>& selectedObjects)
{
    auto& object = BObject::ref(handle);

    item->setText(0, object.name());
    item->setData(0, s_ObjectRole, QVariant::fromValue(handle));
    item->setExpanded(expandedObjects.contains(handle));
    item->setSelected(selectedObjects.contains(handle));

    for (BObjectHandle child : object.children())
        addObjectToTree(child, new QTreeWidgetItem(item), expandedObjects, selectedObjects);
}

void BHierarchyPanel::buildExpandedObjectsSet(
    QTreeWidgetItem* item,
    std::unordered_set<BObjectHandle>& expandedObjects)
{
    const auto handle = item->data(0, s_ObjectRole).value<BObjectHandle>();
    
    if (item->isExpanded())
        expandedObjects.insert(handle);

    for (int i = 0; i < item->childCount(); ++i)
        buildExpandedObjectsSet(item->child(i), expandedObjects);
}

void BHierarchyPanel::syncTreeItem(QTreeWidgetItem* item)
{
    const auto handle = item->data(0, s_ObjectRole).value<BObjectHandle>();
    item->setText(0, BObject::ref(handle).name());
    for (int i = 0; i < item->childCount(); ++i)
        syncTreeItem(item->child(i));
}

void BHierarchyPanel::treeDoubleClicked(QTreeWidgetItem* item, int column)
{
    const auto handle = item->data(column, s_ObjectRole).value<BObjectHandle>();
    Q_EMIT objectSelected(handle);
}

} // namespace bevel
