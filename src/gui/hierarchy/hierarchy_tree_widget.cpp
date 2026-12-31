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
    setSelectionMode(QTreeWidget::ExtendedSelection);

    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);
    setDragDropMode(QTreeWidget::InternalMove);
    setDefaultDropAction(Qt::MoveAction);
}

BObjectHandle BHierarchyTreeWidget::toHandle(QTreeWidgetItem* item)
{
    return item ? item->data(0, s_objectRole).value<BObjectHandle>() : BObjectHandle{};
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
            Q_EMIT objectMoved(toHandle(draggedItem), toHandle(newParentItem), newIndex);
    }
}

void BHierarchyTreeWidget::contextMenuEvent(QContextMenuEvent* event)
{
    const QPoint globalPos = viewport()->mapToGlobal(event->pos());
    if (QTreeWidgetItem* item = itemAt(event->pos()))
    {
        if (!item->isSelected())
        {
            clearSelection();
            item->setSelected(true);
        }

        if (selectedItems().size() > 1)
            showMultiItemContextMenu(globalPos);
        else
            showItemContextMenu(globalPos, item);
    }
    else
        showTreeContextMenu(globalPos);
}

void BHierarchyTreeWidget::showTreeContextMenu(QPoint globalPos)
{
    QMenu menu(this);

    QAction* newObjectAction = menu.addAction(str::load(str::Action::Object::New));
    menu.addSeparator();
    QAction* pasteObjectAction = menu.addAction(str::load(str::Action::Object::Paste));

    QAction* selectedAction = menu.exec(globalPos);

    if (selectedAction == newObjectAction)
        Q_EMIT newObject();
    else if (selectedAction == pasteObjectAction)
        Q_EMIT pasteObject();
}

void BHierarchyTreeWidget::showItemContextMenu(QPoint globalPos, QTreeWidgetItem* item)
{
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

    QAction* selectedAction = menu.exec(globalPos);

    if (selectedAction == newObjectAction)
        Q_EMIT newObject(toHandle(item));
    else if (selectedAction == copyObjectAction)
        Q_EMIT copyObject(toHandle(item));
    else if (selectedAction == cutObjectAction)
        Q_EMIT cutObject(toHandle(item));
    else if (selectedAction == pasteObjectAction)
        Q_EMIT pasteObject(toHandle(item));
    else if (selectedAction == duplicateObjectAction)
        Q_EMIT duplicateObject(toHandle(item));
    else if (selectedAction == deleteObjectAction)
        Q_EMIT deleteObject(toHandle(item));
    else if (selectedAction == deleteObjectRecursiveAction)
        Q_EMIT deleteObjectRecursive(toHandle(item));
}

void BHierarchyTreeWidget::showMultiItemContextMenu(QPoint globalPos)
{
    QMenu menu(this);

    QAction* copyObjectsAction = menu.addAction(str::load(str::Action::Object::CopyMulti));
    QAction* cutObjectsAction = menu.addAction(str::load(str::Action::Object::CutMulti));
    QAction* duplicateObjectsAction = menu.addAction(str::load(str::Action::Object::DuplicateMulti));
    menu.addSeparator();
    QAction* deleteObjectsAction = menu.addAction(str::load(str::Action::Object::DeleteMulti));
    QAction* deleteObjectsRecursiveAction = menu.addAction(str::load(str::Action::Object::DeleteRecursiveMulti));

    QAction* selectedAction = menu.exec(globalPos);

    const auto items = selectedItems();
    std::vector<BObjectHandle> handles;
    handles.reserve(items.size());
    for (auto* item : items)
        handles.push_back(toHandle(item));

    if (selectedAction == copyObjectsAction)
        Q_EMIT copyObjects(handles);
    else if (selectedAction == cutObjectsAction)
        Q_EMIT cutObjects(handles);
    else if (selectedAction == duplicateObjectsAction)
        Q_EMIT duplicateObjects(handles);
    else if (selectedAction == deleteObjectsAction)
        Q_EMIT deleteObjects(handles);
    else if (selectedAction == deleteObjectsRecursiveAction)
        Q_EMIT deleteObjectsRecursive(handles);
}

} // namespace bevel
