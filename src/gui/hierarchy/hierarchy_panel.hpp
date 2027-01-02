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
    explicit BHierarchyPanel(BDocument& document, QWidget* parent = nullptr);

Q_SIGNALS:
    void objectSelected(BEntityHandle<BObject> object);

public:
    BHierarchyTreeWidget* tree();

    void syncTreeItems();

private:
    void rebuildTree();
    void selectObject(BEntityHandle<BObject> handle);
    void selectObjects(const std::vector<BEntityHandle<BObject>>& handles);

    void buildExpandedObjectsSet(
        QTreeWidgetItem* item,
        std::unordered_set<BEntityHandleC<BObject>>& expandedObjects);

    void syncTreeItem(QTreeWidgetItem* item);

    void treeDoubleClicked(QTreeWidgetItem* item, int column);

private:
    BDocument& m_document;

    BHierarchyTreeWidget* m_tree = nullptr;
};

} // namespace bevel
