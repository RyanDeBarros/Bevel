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
}

void BHierarchyPanel::updateTree(const BDocument& document)
{
    std::unordered_set<BObjectHandle> expandedObjects;

    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        buildExpandedObjectsSet(m_tree->topLevelItem(i), expandedObjects);

    m_tree->clear();
    addObjectToTree(document.objectRoot(), new QTreeWidgetItem(m_tree), expandedObjects);
}

void BHierarchyPanel::addObjectToTree(
    BObjectHandle handle,
    QTreeWidgetItem* item,
    const std::unordered_set<BObjectHandle>& expandedObjects)
{
    auto& object = BObject::ref(handle);

    item->setText(0, object.name());
    item->setData(0, s_ObjectRole, QVariant::fromValue(handle));
    item->setExpanded(expandedObjects.contains(handle));

    for (BObjectHandle child : object.children())
        addObjectToTree(child, new QTreeWidgetItem(item), expandedObjects);
}

void BHierarchyPanel::buildExpandedObjectsSet(
    QTreeWidgetItem* item,
    std::unordered_set<BObjectHandle>& expandedObjects)
{
    auto handle = item->data(0, s_ObjectRole).value<BObjectHandle>();
    
    if (item->isExpanded())
        expandedObjects.insert(handle);

    for (int i = 0; i < item->childCount(); ++i)
        buildExpandedObjectsSet(item->child(i), expandedObjects);
}

} // namespace bevel
