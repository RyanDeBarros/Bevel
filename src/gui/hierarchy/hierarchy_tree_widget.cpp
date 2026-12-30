#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include <QDropEvent>

namespace bevel
{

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
            Q_EMIT itemMoved(*draggedItem, newParentItem, newIndex);
        }
    }
}

} // namespace bevel
