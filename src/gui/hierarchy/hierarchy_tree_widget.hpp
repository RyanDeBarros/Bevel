#pragma once

#include "core/gc/handle.hpp"

#include <QTreeWidget>

namespace bevel
{

class BDocument;
class BObject;

class BHierarchyTreeWidget
    : public QTreeWidget
{
    Q_OBJECT;

public:
    explicit BHierarchyTreeWidget(BDocument& document, QWidget* parent = nullptr);

Q_SIGNALS:
    void objectSelected(BEntityHandle<BObject> object);
    void objectVisibilityChanged(BEntityHandle<BObject> handle);

public:
    BEntityHandleC<BObject> toHandle(QTreeWidgetItem* item) const;
    BEntityHandle<BObject> toHandle(QTreeWidgetItem* item);
    QTreeWidgetItem* toItem(BEntityHandleC<BObject> handle);
    
    void clearTree();
    void syncTreeItems();

protected:
    void dropEvent(QDropEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    using QTreeWidget::clear;

    void rebuildTree();
    void buildExpandedObjectsSet(
        QTreeWidgetItem* item,
        std::unordered_set<BEntityHandleC<BObject>>& expandedObjects);

    void selectObject(BEntityHandle<BObject> handle);
    void selectObjects(const std::vector<BEntityHandle<BObject>>& handles);

    void syncTreeItem(QTreeWidgetItem* item);
    void treeDoubleClicked(QTreeWidgetItem* item, int column);

    QTreeWidgetItem* newRootItem(BEntityHandle<BObject> handle);
    QTreeWidgetItem* newItem(QTreeWidgetItem* parent, BEntityHandle<BObject> handle);
    void configureNewItem(QTreeWidgetItem* item, BEntityHandle<BObject> handle);
    void addItemControls(QTreeWidgetItem* item, BEntityHandle<BObject> handle);

    void showTreeContextMenu(QPoint pos);
    void showItemContextMenu(QPoint pos);
    void showMultiItemContextMenu(QPoint pos);

    BEntityHandleC<BObject> selectedHandleC() const;
    BEntityHandle<BObject> selectedHandle();
    std::vector<BEntityHandleC<BObject>> selectedHandlesC() const;
    std::vector<BEntityHandle<BObject>> selectedHandles();

    void selectAllObjects();
    void selectChildrenObjects();
    void selectRecursive(QTreeWidgetItem& item);
    
    static BEntityHandle<BObject> toHandleImpl(QTreeWidgetItem* item);

private:
    static const Qt::ItemDataRole s_objectRole;

    BDocument& m_document;
    std::unordered_map<BEntityHandleC<BObject>, QTreeWidgetItem*> m_itemLut;
    bool m_blockTreeRebuild = false;
};

} // namespace bevel
