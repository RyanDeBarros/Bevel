#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include <QDropEvent>

namespace bevel
{

BHierarchyTreeWidget::BHierarchyTreeWidget(QWidget* parent)
    : QTreeWidget(parent)
{
    setExpandsOnDoubleClick(false);
    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);
    setDragDropMode(QTreeWidget::InternalMove);
    setDefaultDropAction(Qt::MoveAction);
}

void BHierarchyTreeWidget::startDrag(Qt::DropActions supportedActions)
{
    auto* item = currentItem();
    if (!item || !item->parent())
        return;

    QTreeWidget::startDrag(supportedActions);
}

void BHierarchyTreeWidget::dropEvent(QDropEvent* event)
{
    auto* draggedItem = currentItem();

    if (!draggedItem || !draggedItem->parent())
    {
        event->ignore();
        return;
    }

    auto* targetItem = itemAt(event->position().toPoint());
    if (targetItem && !targetItem->parent())
    {
        event->ignore();
        return;
    }

    QTreeWidget::dropEvent(event);

    if (event->isAccepted())
    {
        auto* newParentItem = draggedItem->parent();
        const int newIndex = newParentItem ? newParentItem->indexOfChild(draggedItem) : 0;

        draggedItem->setSelected(true);

        Q_EMIT itemMoved(draggedItem, newParentItem, newIndex);
    }
}

} // namespace bevel
