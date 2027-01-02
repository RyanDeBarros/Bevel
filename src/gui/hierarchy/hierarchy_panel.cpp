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

    m_tree = new BHierarchyTreeWidget();
    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, &BHierarchyPanel::treeDoubleClicked);
    connect(expandAll, &QToolButton::pressed, m_tree, &QTreeWidget::expandAll);
    connect(collapseAll, &QToolButton::pressed, m_tree, &QTreeWidget::collapseAll);
    layout->addWidget(m_tree, 1);

    rebuildTree();

    // TODO emit directly instead of adding signals to tree
    connect(
        m_tree,
        &BHierarchyTreeWidget::objectMoved,
        this,
        [this](BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex) {
        QSignalBlocker block(&m_document);
        m_document.moveObject(handle, parentHandle, newIndex);
    });

    connect(m_tree, qOverload<>(&BHierarchyTreeWidget::newObject),
        &m_document, qOverload<>(&BDocument::newObject));
    connect(m_tree, qOverload<>(&BHierarchyTreeWidget::pasteObject),
        &m_document, qOverload<>(&BDocument::pasteObject));
    connect(m_tree, qOverload<BObjectHandle>(&BHierarchyTreeWidget::newObject),
        &m_document, qOverload<BObjectHandle>(&BDocument::newObject));
    connect(m_tree, &BHierarchyTreeWidget::copyObject,
        &m_document, &BDocument::copyObject);
    connect(m_tree, &BHierarchyTreeWidget::cutObject,
        &m_document, &BDocument::cutObject);
    connect(m_tree, qOverload<BObjectHandle>(&BHierarchyTreeWidget::pasteObject),
        &m_document, qOverload<BObjectHandle>(&BDocument::pasteObject));
    connect(m_tree, &BHierarchyTreeWidget::duplicateObject,
        &m_document, &BDocument::duplicateObject);
    connect(m_tree, &BHierarchyTreeWidget::deleteObject,
        &m_document, &BDocument::deleteObject);
    connect(m_tree, &BHierarchyTreeWidget::deleteObjectRecursive,
        &m_document, &BDocument::deleteObjectRecursive);
    connect(m_tree, &BHierarchyTreeWidget::copyObjects,
        &m_document, &BDocument::copyObjects);
    connect(m_tree, &BHierarchyTreeWidget::cutObjects,
        &m_document, &BDocument::cutObjects);
    connect(m_tree, &BHierarchyTreeWidget::duplicateObjects,
        &m_document, &BDocument::duplicateObjects);
    connect(m_tree, &BHierarchyTreeWidget::deleteObjects,
        &m_document, &BDocument::deleteObjects);
    connect(m_tree, &BHierarchyTreeWidget::deleteObjectsRecursive,
        &m_document, &BDocument::deleteObjectsRecursive);

    connect(&m_document, &BDocument::hierarchyChanged, this, &BHierarchyPanel::rebuildTree);
    connect(&m_document, &BDocument::selectObject, this, &BHierarchyPanel::selectObject);
    connect(&m_document, &BDocument::selectObjects, this, &BHierarchyPanel::selectObjects);
}

BHierarchyTreeWidget* BHierarchyPanel::tree()
{
    return m_tree;
}

void BHierarchyPanel::syncTreeItems()
{
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        syncTreeItem(m_tree->topLevelItem(i));
}

void BHierarchyPanel::rebuildTree()
{
    std::unordered_set<BObjectHandleC> expandedObjects;

    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        buildExpandedObjectsSet(m_tree->topLevelItem(i), expandedObjects);

    std::unordered_set<BObjectHandleC> selectedObjects;
    for (auto* item : m_tree->selectedItems())
        selectedObjects.insert(m_tree->toHandle(item));

    m_tree->clearTree();

    std::stack<std::pair<QTreeWidgetItem*, BObjectHandle>> parents;

    for (BObjectHandle root : m_document.objectRoots())
    {
        auto* rootItem = m_tree->newRootItem(root);
        rootItem->setExpanded(expandedObjects.contains(root));
        rootItem->setSelected(selectedObjects.contains(root));
        parents.push(std::make_pair(rootItem, root));
    }

    while (!parents.empty())
    {
        auto [parentItem, parentHandle] = parents.top();
        parents.pop();

        for (BObjectHandle childHandle : BObject::ref(parentHandle).children())
        {
            auto* childItem = m_tree->newItem(parentItem, childHandle);
            childItem->setExpanded(expandedObjects.contains(childHandle));
            childItem->setSelected(selectedObjects.contains(childHandle));
            parents.push(std::make_pair(childItem, childHandle));
        }
    }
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
        if (auto* item = m_tree->toItem(handle))
        {
            QTreeWidgetItem* expand = item;
            while (expand)
            {
                expand->setExpanded(true);
                expand = expand->parent();
            }

            item->setExpanded(true);
            item->setSelected(true);
            Q_EMIT objectSelected(handle);
        }
    }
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
