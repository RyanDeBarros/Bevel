#pragma once

#include "core/handle.hpp"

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
    void deleteObject(BEntityHandle<BObject> handle);
    void deleteObjectRecursive(BEntityHandle<BObject> handle);
    void copyObject(BEntityHandle<BObject> handle);
    void cutObject(BEntityHandle<BObject> handle);
    void pasteObject(BEntityHandle<BObject> handle);
    void duplicateObject(BEntityHandle<BObject> handle);

protected:
    void dropEvent(QDropEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    void showTreeContextMenu(QPoint pos);
    void showItemContextMenu(QPoint pos, QTreeWidgetItem& item);

public:
    static const Qt::ItemDataRole s_objectRole;
};

} // namespace bevel
