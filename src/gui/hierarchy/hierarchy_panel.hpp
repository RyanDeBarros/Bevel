#pragma once

#include "core/gc/handle.hpp"

#include <QWidget>

#include <unordered_set>

class QTreeWidget;
class QTreeWidgetItem;

namespace bevel
{

class BDocument;
class BHierarchyTreeWidget;
class BObject;

class BHierarchyPanel
    : public QWidget
{
    Q_OBJECT;

public:
    explicit BHierarchyPanel(QWidget* parent = nullptr);

Q_SIGNALS:
    void objectSelected(BEntityHandle<BObject> object);

public:
    BHierarchyTreeWidget* tree();

    void rebuildTree(const BDocument& document);
    void syncTreeItems();
    void selectObject(BEntityHandle<BObject> handle);
    void selectObjects(const std::vector<BEntityHandle<BObject>>& handles);

private:
    void addObjectToTree(
        BEntityHandleC<BObject> handle,
        QTreeWidgetItem* item,
        const std::unordered_set<BEntityHandleC<BObject>>& expandedObjects,
        const std::unordered_set<BEntityHandleC<BObject>>& selectedObjects);

    void buildExpandedObjectsSet(
        QTreeWidgetItem* item,
        std::unordered_set<BEntityHandleC<BObject>>& expandedObjects);

    void syncTreeItem(QTreeWidgetItem* item);

    void treeDoubleClicked(QTreeWidgetItem* item, int column);

private:
    BHierarchyTreeWidget* m_tree = nullptr;
    std::unordered_map<BEntityHandleC<BObject>, QTreeWidgetItem*> m_itemLut;
};

} // namespace bevel
