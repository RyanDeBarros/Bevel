#pragma once

#include "core/gc/handle.hpp"

#include <QTreeWidget>

namespace bevel
{

class BObject;

class BHierarchyTreeWidget
    : public QTreeWidget
{
    Q_OBJECT;

public:
    explicit BHierarchyTreeWidget(QWidget* parent = nullptr);

Q_SIGNALS:
    void objectMoved(BEntityHandle<BObject> handle, BEntityHandle<BObject> parentHandle, size_t newIndex);
    
    void newObject();
    void pasteObject();
    
    void newObject(BEntityHandle<BObject> parent);
    void copyObject(BEntityHandleC<BObject> handle);
    void cutObject(BEntityHandle<BObject> handle);
    void pasteObject(BEntityHandle<BObject> underParent);
    void duplicateObject(BEntityHandle<BObject> handle);
    void deleteObject(BEntityHandle<BObject> handle);
    void deleteObjectRecursive(BEntityHandle<BObject> handle);

    void copyObjects(const std::vector<BEntityHandleC<BObject>>& handles);
    void cutObjects(const std::vector<BEntityHandle<BObject>>& handles);
    void duplicateObjects(const std::vector<BEntityHandle<BObject>>& handles);
    void deleteObjects(const std::vector<BEntityHandle<BObject>>& handles);
    void deleteObjectsRecursive(const std::vector<BEntityHandle<BObject>>& handles);

    void objectVisibilityChanged(BEntityHandle<BObject> handle);

public:
    BEntityHandleC<BObject> toHandle(QTreeWidgetItem* item) const;
    BEntityHandle<BObject> toHandle(QTreeWidgetItem* item);
    QTreeWidgetItem* toItem(BEntityHandleC<BObject> handle);
    
    QTreeWidgetItem* newRootItem(BEntityHandle<BObject> handle);
    QTreeWidgetItem* newItem(QTreeWidgetItem* parent, BEntityHandle<BObject> handle);

    void clearTree();

protected:
    void dropEvent(QDropEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    using QTreeWidget::clear;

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

    std::unordered_map<BEntityHandleC<BObject>, QTreeWidgetItem*> m_itemLut;
};

} // namespace bevel
