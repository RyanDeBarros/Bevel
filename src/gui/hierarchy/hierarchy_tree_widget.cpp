#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/objects/object.hpp"

#include <generated/locale/en.hpp>

#include <QDropEvent>
#include <QMenu>

namespace bevel
{

const Qt::ItemDataRole BHierarchyTreeWidget::s_objectRole = Qt::UserRole;

BHierarchyTreeWidget::BHierarchyTreeWidget(QWidget* parent)
    : QTreeWidget(parent)
{
    setExpandsOnDoubleClick(false);
    setHeaderHidden(true);

    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);
    setDragDropMode(QTreeWidget::InternalMove);
    setDefaultDropAction(Qt::MoveAction);
}

void BHierarchyTreeWidget::dropEvent(QDropEvent* event)
{
    auto* draggedItem = currentItem();

    if (!draggedItem)
    {
        event->ignore();
        return;
    }

    QTreeWidget::dropEvent(event);

    if (event->isAccepted())
    {
        setCurrentItem(draggedItem);

        auto* newParentItem = draggedItem->parent();
        const int newIndex = newParentItem
            ? newParentItem->indexOfChild(draggedItem)
            : indexOfTopLevelItem(draggedItem);

        if (newIndex >= 0)
        {
            BObjectHandle handle = draggedItem->data(0, s_objectRole).value<BObjectHandle>();
            BObjectHandle parentHandle = newParentItem
                ? newParentItem->data(0, s_objectRole).value<BObjectHandle>()
                : BObjectHandle{};

            Q_EMIT objectMoved(handle, parentHandle, newIndex);
        }
    }
}

void BHierarchyTreeWidget::contextMenuEvent(QContextMenuEvent* event)
{
    if (QTreeWidgetItem* item = itemAt(event->pos()))
    {
        if (!item->isSelected())
        {
            clearSelection();
            item->setSelected(true);
        }

        showItemContextMenu(viewport()->mapToGlobal(event->pos()), *item);
    }
    else
        showTreeContextMenu(viewport()->mapToGlobal(event->pos()));
}

void BHierarchyTreeWidget::showTreeContextMenu(QPoint pos)
{
    QMenu menu(this);

    QAction* newObjectAction = menu.addAction(en::load(en::Action::NewObject));

    QAction* selectedAction = menu.exec(pos);

    if (selectedAction == newObjectAction)
    {
        Q_EMIT newObject();
    }
}

void BHierarchyTreeWidget::showItemContextMenu(QPoint pos, QTreeWidgetItem& item)
{
    QMenu menu(this);

    // TODO namespace should be 'str', not 'en', and include <generated/strings.hpp>
    QAction* newObjectAction = menu.addAction(en::load(en::Action::NewObject));
    menu.addSeparator();
    QAction* deleteObjectAction = menu.addAction(en::load(en::Action::DeleteObject));
    QAction* deleteObjectRecursiveAction = menu.addAction(en::load(en::Action::DeleteObjectRecursive));

    QAction* selectedAction = menu.exec(pos);

    if (selectedAction == newObjectAction)
    {
        Q_EMIT newObject(item.data(0, s_objectRole).value<BObjectHandle>());
    }
    else if (selectedAction == deleteObjectAction)
    {
        Q_EMIT deleteObject(item.data(0, s_objectRole).value<BObjectHandle>());
    }
    else if (selectedAction == deleteObjectRecursiveAction)
    {
        Q_EMIT deleteObjectRecursive(item.data(0, s_objectRole).value<BObjectHandle>());
    }
}

} // namespace bevel
