#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/objects/object.hpp"

#include <generated/strings.hpp>

#include <QDropEvent>
#include <QMenu>
#include <QShortcut>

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

    auto* copyShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_C), this);
    connect(copyShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT copyObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT copyObjects(selectedHandlesC());
    });

    auto* cutShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_X), this);
    connect(cutShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT cutObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT cutObjects(selectedHandles());
    });

    auto* pasteShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_V), this);
    connect(pasteShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().empty())
            Q_EMIT pasteObject();
        else
            Q_EMIT pasteObject(selectedHandle());
    });

    auto* duplicateShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_D), this);
    connect(duplicateShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT duplicateObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT duplicateObjects(selectedHandles());
    });

    auto* deleteShortcut = new QShortcut(QKeySequence(Qt::Key_Delete), this);
    connect(deleteShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT deleteObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT deleteObjects(selectedHandles());
    });

    auto* deleteRecursiveShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Delete), this);
    connect(deleteRecursiveShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT deleteObjectRecursive(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT deleteObjectsRecursive(selectedHandles());
    });
}

BObjectHandle BHierarchyTreeWidget::toHandle(QTreeWidgetItem* item) const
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
            showItemContextMenu(globalPos);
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

void BHierarchyTreeWidget::showItemContextMenu(QPoint globalPos)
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
        Q_EMIT newObject(selectedHandle());
    else if (selectedAction == copyObjectAction)
        Q_EMIT copyObject(selectedHandle());
    else if (selectedAction == cutObjectAction)
        Q_EMIT cutObject(selectedHandle());
    else if (selectedAction == pasteObjectAction)
        Q_EMIT pasteObject(selectedHandle());
    else if (selectedAction == duplicateObjectAction)
        Q_EMIT duplicateObject(selectedHandle());
    else if (selectedAction == deleteObjectAction)
        Q_EMIT deleteObject(selectedHandle());
    else if (selectedAction == deleteObjectRecursiveAction)
        Q_EMIT deleteObjectRecursive(selectedHandle());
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

    if (selectedAction == copyObjectsAction)
        Q_EMIT copyObjects(selectedHandlesC());
    else if (selectedAction == cutObjectsAction)
        Q_EMIT cutObjects(selectedHandles());
    else if (selectedAction == duplicateObjectsAction)
        Q_EMIT duplicateObjects(selectedHandles());
    else if (selectedAction == deleteObjectsAction)
        Q_EMIT deleteObjects(selectedHandles());
    else if (selectedAction == deleteObjectsRecursiveAction)
        Q_EMIT deleteObjectsRecursive(selectedHandles());
}

BObjectHandle BHierarchyTreeWidget::selectedHandle() const
{
    return toHandle(selectedItems().first());
}

std::vector<BObjectHandleC> BHierarchyTreeWidget::selectedHandlesC() const
{
    const auto items = selectedItems();
    std::vector<BObjectHandleC> handles;
    handles.reserve(items.size());
    for (auto* item : items)
        handles.push_back(toHandle(item));
    return handles;
}

std::vector<BObjectHandle> BHierarchyTreeWidget::selectedHandles() const
{
    const auto items = selectedItems();
    std::vector<BObjectHandle> handles;
    handles.reserve(items.size());
    for (auto* item : items)
        handles.push_back(toHandle(item));
    return handles;
}

} // namespace bevel
