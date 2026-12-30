#pragma once

#include "core/handle.hpp"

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
    void objectMoved(BEntityHandle<BObject> handle, BEntityHandle<BObject> parentHandle, size_t newIndex);
    void newObject();
    void newObject(BEntityHandle<BObject> parent);
    void deleteObject(BEntityHandle<BObject> handle);
    void deleteObjectRecursive(BEntityHandle<BObject> handle);

public:
    void rebuildTree(const BDocument& document);
    void syncTreeItems();
    void selectObject(BEntityHandle<BObject> handle);

private:
    void addObjectToTree(
        BEntityHandle<BObject> handle,
        QTreeWidgetItem* item,
        const std::unordered_set<BEntityHandle<BObject>>& expandedObjects,
        const std::unordered_set<BEntityHandle<BObject>>& selectedObjects);

    void buildExpandedObjectsSet(
        QTreeWidgetItem* item,
        std::unordered_set<BEntityHandle<BObject>>& expandedObjects);

    void syncTreeItem(QTreeWidgetItem* item);

    void treeDoubleClicked(QTreeWidgetItem* item, int column);

private:
    BHierarchyTreeWidget* m_tree = nullptr;
    std::unordered_map<BEntityHandle<BObject>, QTreeWidgetItem*> m_itemLut;
};

} // namespace bevel
