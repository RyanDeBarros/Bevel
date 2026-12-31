#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/objects/object.hpp"

#include <generated/strings.hpp>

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

    QAction* newObjectAction = menu.addAction(str::load(str::Action::Object::New));
    menu.addSeparator();
    QAction* pasteObjectAction = menu.addAction(str::load(str::Action::Object::Paste));

    QAction* selectedAction = menu.exec(pos);

    if (selectedAction == newObjectAction)
    {
        Q_EMIT newObject();
    }
    else if (selectedAction == pasteObjectAction)
    {
        Q_EMIT pasteObject();
    }
}

void BHierarchyTreeWidget::showItemContextMenu(QPoint pos, QTreeWidgetItem& item)
{
    const BObjectHandle handle = item.data(0, s_objectRole).value<BObjectHandle>();

    QMenu menu(this);

    QAction* newObjectAction = menu.addAction(str::load(str::Action::Object::New));
    menu.addSeparator();
    QAction* copyObjectAction = menu.addAction(str::load(str::Action::Object::Copy));
    QAction* cutObjectAction = menu.addAction(str::load(str::Action::Object::Cut));
    QAction* pasteObjectAction = menu.addAction(str::load(str::Action::Object::Paste));
    QAction* duplicateObjectAction = menu.addAction(str::load(str::Action::Object::Duplicate));
    menu.addSeparator();
    QAction* deleteObjectAction = menu.addAction(str::load(str::Action::Object::Delete));
    QAction* deleteObjectRecursiveAction = menu.addAction(str::load(str::Action::Object::DeleteRecursive));

    QAction* selectedAction = menu.exec(pos);

    if (selectedAction == newObjectAction)
    {
        Q_EMIT newObject(handle);
    }
    else if (selectedAction == copyObjectAction)
    {
        Q_EMIT copyObject(handle);
    }
    else if (selectedAction == cutObjectAction)
    {
        Q_EMIT cutObject(handle);
    }
    else if (selectedAction == pasteObjectAction)
    {
        Q_EMIT pasteObject(handle);
    }
    else if (selectedAction == duplicateObjectAction)
    {
        Q_EMIT duplicateObject(handle);
    }
    else if (selectedAction == deleteObjectAction)
    {
        Q_EMIT deleteObject(handle);
    }
    else if (selectedAction == deleteObjectRecursiveAction)
    {
        Q_EMIT deleteObjectRecursive(handle);
    }
}

} // namespace bevel
