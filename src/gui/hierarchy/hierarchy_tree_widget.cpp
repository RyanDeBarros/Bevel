#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "core/objects/object.hpp"
#include "core/objects/object_type.hpp"

#include <generated/icons.hpp>
#include <generated/strings.hpp>
#include <generated/sheets.hpp>

#include <QDropEvent>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMenu>
#include <QShortcut>
#include <QToolButton>

namespace bevel
{

const Qt::ItemDataRole BHierarchyTreeWidget::s_objectRole = Qt::UserRole;

BHierarchyTreeWidget::BHierarchyTreeWidget(QWidget* parent)
    : QTreeWidget(parent)
{
    setExpandsOnDoubleClick(false);
    setHeaderHidden(true);
    setSelectionMode(QTreeWidget::ExtendedSelection);

    setColumnCount(2);
    header()->setStretchLastSection(false);
    header()->setSectionResizeMode(0, QHeaderView::Stretch);
    header()->setSectionResizeMode(1, QHeaderView::Fixed);

    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);
    setDragDropMode(QTreeWidget::InternalMove);
    setDefaultDropAction(Qt::MoveAction);

    auto* selectAllShortcut = new QShortcut(Qt::CTRL | Qt::Key_A, this);
    connect(selectAllShortcut, &QShortcut::activated, this, &BHierarchyTreeWidget::selectAllObjects);

    auto* copyShortcut = new QShortcut(Qt::CTRL | Qt::Key_C, this);
    connect(copyShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT copyObject(selectedHandleC());
        else if (selectedItems().size() > 1)
            Q_EMIT copyObjects(selectedHandlesC());
    });

    auto* cutShortcut = new QShortcut(Qt::CTRL | Qt::Key_X, this);
    connect(cutShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT cutObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT cutObjects(selectedHandles());
    });

    auto* pasteShortcut = new QShortcut(Qt::CTRL | Qt::Key_V, this);
    connect(pasteShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().empty())
            Q_EMIT pasteObject();
        else
            Q_EMIT pasteObject(selectedHandle());
    });

    auto* duplicateShortcut = new QShortcut(Qt::CTRL | Qt::Key_D, this);
    connect(duplicateShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT duplicateObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT duplicateObjects(selectedHandles());
    });

    auto* deleteShortcut = new QShortcut(Qt::Key_Delete, this);
    connect(deleteShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT deleteObject(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT deleteObjects(selectedHandles());
    });

    auto* deleteRecursiveShortcut = new QShortcut(Qt::CTRL | Qt::Key_Delete, this);
    connect(deleteRecursiveShortcut, &QShortcut::activated, this, [this]() {
        if (selectedItems().size() == 1)
            Q_EMIT deleteObjectRecursive(selectedHandle());
        else if (selectedItems().size() > 1)
            Q_EMIT deleteObjectsRecursive(selectedHandles());
    });
}

BObjectHandleC BHierarchyTreeWidget::toHandle(QTreeWidgetItem* item) const
{
    return toHandleImpl(item);
}

BObjectHandle BHierarchyTreeWidget::toHandle(QTreeWidgetItem* item)
{
    return toHandleImpl(item);
}

QTreeWidgetItem* BHierarchyTreeWidget::toItem(BEntityHandleC<BObject> handle)
{
    if (auto it = m_itemLut.find(handle); it != m_itemLut.end())
        return it->second;
    else
        return nullptr;
}

QTreeWidgetItem* BHierarchyTreeWidget::newRootItem(BEntityHandle<BObject> handle)
{
    auto* item = new QTreeWidgetItem(this);
    configureNewItem(item, handle);
    return item;
}

QTreeWidgetItem* BHierarchyTreeWidget::newItem(QTreeWidgetItem* parent, BEntityHandle<BObject> handle)
{
    auto* item = new QTreeWidgetItem(parent);
    configureNewItem(item, handle);
    return item;
}

void BHierarchyTreeWidget::clearTree()
{
    clear();
    m_itemLut.clear();
}

void BHierarchyTreeWidget::dropEvent(QDropEvent* event)
{
    const auto draggedItems = selectedItems();

    if (draggedItems.empty())
    {
        event->ignore();
        return;
    }

    QTreeWidget::dropEvent(event);

    if (!event->isAccepted())
        return;

    for (QTreeWidgetItem* item : draggedItems)
    {
        if (!item)
            continue;

        item->setSelected(true);

        QTreeWidgetItem* parent = item;
        while (parent)
        {
            parent->setExpanded(true);
            parent = parent->parent();
        }

        addItemControls(item, toHandle(item));

        auto* newParentItem = item->parent();
        const int newIndex = newParentItem
            ? newParentItem->indexOfChild(item)
            : indexOfTopLevelItem(item);

        if (newIndex >= 0)
            Q_EMIT objectMoved(toHandle(item), toHandle(newParentItem), newIndex);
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

void BHierarchyTreeWidget::configureNewItem(QTreeWidgetItem* item, BEntityHandle<BObject> handle)
{
    item->setData(0, s_objectRole, QVariant::fromValue(handle));
    m_itemLut[handle] = item;

    const auto& object = BObject::ref(handle);
    item->setText(0, object.name());
    item->setIcon(0, objectTypeIcon(object.type()));

    addItemControls(item, handle);
}

void BHierarchyTreeWidget::addItemControls(QTreeWidgetItem* item, BEntityHandle<BObject> handle)
{
    auto* widget = new QWidget();

    auto* layout = new QHBoxLayout(widget);
    layout->addStretch();
    layout->setContentsMargins(0, 0, 0, 0);

    auto* visibleButton = new QToolButton();
    visibleButton->setCheckable(true);
    visibleButton->setStyleSheet(sheets::load(sheets::ToolButton::NoCheckedOverlay));
    visibleButton->setAutoRaise(true);
    visibleButton->setMaximumHeight(32);
    visibleButton->setToolTip(str::load(str::Object::ToggleVisibility));

    const auto& object = BObject::ref(handle);
    const bool visible = object.isVisible();
    BObject::ref(handle).setVisible(visible);
    visibleButton->setIcon(visible ? icons::load(icons::Visible) : icons::load(icons::Hidden));

    connect(visibleButton, &QToolButton::toggled, this, [this, handle, visibleButton](bool checked) {
        BObject::ref(handle).setVisible(checked);
        visibleButton->setIcon(checked ? icons::load(icons::Visible) : icons::load(icons::Hidden));
        Q_EMIT objectVisibilityChanged(handle);
    });
    layout->addWidget(visibleButton);

    setItemWidget(item, 1, widget);
}

void BHierarchyTreeWidget::showTreeContextMenu(QPoint globalPos)
{
    QMenu menu(this);

    QAction* newObjectAction = menu.addAction(str::load(str::Action::Object::New));
    newObjectAction->setIcon(icons::load(icons::New));
    menu.addSeparator();
    QAction* selectAllAction = menu.addAction(str::load(str::Action::Object::SelectAll));
    selectAllAction->setIcon(icons::load(icons::SelectAll));
    selectAllAction->setShortcut(Qt::CTRL | Qt::Key_A);
    menu.addSeparator();
    QAction* pasteObjectAction = menu.addAction(str::load(str::Action::Object::Paste));
    pasteObjectAction->setIcon(icons::load(icons::Paste));
    pasteObjectAction->setShortcut(Qt::CTRL | Qt::Key_V);

    QAction* selectedAction = menu.exec(globalPos);

    if (selectedAction == newObjectAction)
        Q_EMIT newObject();
    else if (selectedAction == selectAllAction)
        selectAllObjects();
    else if (selectedAction == pasteObjectAction)
        Q_EMIT pasteObject();
}

void BHierarchyTreeWidget::showItemContextMenu(QPoint globalPos)
{
    QMenu menu(this);

    QAction* newObjectAction = menu.addAction(str::load(str::Action::Object::New));
    newObjectAction->setIcon(icons::load(icons::New));
    menu.addSeparator();
    QAction* selectAllAction = menu.addAction(str::load(str::Action::Object::SelectAll));
    selectAllAction->setIcon(icons::load(icons::SelectAll));
    selectAllAction->setShortcut(Qt::CTRL | Qt::Key_A);
    QAction* selectChildrenAction = menu.addAction(str::load(str::Action::Object::SelectChildren));
    selectChildrenAction->setIcon(icons::load(icons::SelectChildren));
    menu.addSeparator();
    QAction* copyObjectAction = menu.addAction(str::load(str::Action::Object::Copy));
    copyObjectAction->setIcon(icons::load(icons::Copy));
    copyObjectAction->setShortcut(Qt::CTRL | Qt::Key_C);
    QAction* cutObjectAction = menu.addAction(str::load(str::Action::Object::Cut));
    cutObjectAction->setIcon(icons::load(icons::Cut));
    cutObjectAction->setShortcut(Qt::CTRL | Qt::Key_X);
    QAction* pasteObjectAction = menu.addAction(str::load(str::Action::Object::Paste));
    pasteObjectAction->setIcon(icons::load(icons::Paste));
    pasteObjectAction->setShortcut(Qt::CTRL | Qt::Key_V);
    QAction* duplicateObjectAction = menu.addAction(str::load(str::Action::Object::Duplicate));
    duplicateObjectAction->setIcon(icons::load(icons::Duplicate));
    duplicateObjectAction->setShortcut(Qt::CTRL | Qt::Key_D);
    menu.addSeparator();
    QAction* deleteObjectAction = menu.addAction(str::load(str::Action::Object::Delete));
    deleteObjectAction->setIcon(icons::load(icons::Delete));
    deleteObjectAction->setShortcut(Qt::Key_Delete);
    QAction* deleteObjectRecursiveAction = menu.addAction(str::load(str::Action::Object::DeleteRecursive));
    deleteObjectRecursiveAction->setIcon(icons::load(icons::DeleteRecursive));
    deleteObjectRecursiveAction->setShortcut(Qt::CTRL | Qt::Key_Delete);

    QAction* selectedAction = menu.exec(globalPos);

    if (selectedAction == newObjectAction)
        Q_EMIT newObject(selectedHandle());
    else if (selectedAction == selectAllAction)
        selectAllObjects();
    else if (selectedAction == selectChildrenAction)
        selectChildrenObjects();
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

    QAction* selectAllAction = menu.addAction(str::load(str::Action::Object::SelectAll));
    selectAllAction->setIcon(icons::load(icons::SelectAll));
    selectAllAction->setShortcut(Qt::CTRL | Qt::Key_A);
    QAction* selectChildrenAction = menu.addAction(str::load(str::Action::Object::SelectChildren));
    selectChildrenAction->setIcon(icons::load(icons::SelectChildren));
    menu.addSeparator();
    QAction* copyObjectsAction = menu.addAction(str::load(str::Action::Object::CopyMulti));
    copyObjectsAction->setIcon(icons::load(icons::Copy));
    copyObjectsAction->setShortcut(Qt::CTRL | Qt::Key_C);
    QAction* cutObjectsAction = menu.addAction(str::load(str::Action::Object::CutMulti));
    cutObjectsAction->setIcon(icons::load(icons::Cut));
    cutObjectsAction->setShortcut(Qt::CTRL | Qt::Key_X);
    QAction* duplicateObjectsAction = menu.addAction(str::load(str::Action::Object::DuplicateMulti));
    duplicateObjectsAction->setIcon(icons::load(icons::Duplicate));
    duplicateObjectsAction->setShortcut(Qt::CTRL | Qt::Key_D);
    menu.addSeparator();
    QAction* deleteObjectsAction = menu.addAction(str::load(str::Action::Object::DeleteMulti));
    deleteObjectsAction->setIcon(icons::load(icons::Delete));
    deleteObjectsAction->setShortcut(Qt::Key_Delete);
    QAction* deleteObjectsRecursiveAction = menu.addAction(str::load(str::Action::Object::DeleteRecursiveMulti));
    deleteObjectsRecursiveAction->setIcon(icons::load(icons::DeleteRecursive));
    deleteObjectsRecursiveAction->setShortcut(Qt::CTRL | Qt::Key_Delete);

    QAction* selectedAction = menu.exec(globalPos);

    if (selectedAction == selectAllAction)
        selectAllObjects();
    else if (selectedAction == selectChildrenAction)
        selectChildrenObjects();
    else if (selectedAction == copyObjectsAction)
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

BObjectHandleC BHierarchyTreeWidget::selectedHandleC() const
{
    return toHandle(selectedItems().first());
}

BObjectHandle BHierarchyTreeWidget::selectedHandle()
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

std::vector<BObjectHandle> BHierarchyTreeWidget::selectedHandles()
{
    const auto items = selectedItems();
    std::vector<BObjectHandle> handles;
    handles.reserve(items.size());
    for (auto* item : items)
        handles.push_back(toHandle(item));
    return handles;
}

void BHierarchyTreeWidget::selectAllObjects()
{
    selectAll();
}

void BHierarchyTreeWidget::selectChildrenObjects()
{
    const auto originalItems = selectedItems();
    for (QTreeWidgetItem* item : originalItems)
        selectRecursive(*item);
}

void BHierarchyTreeWidget::selectRecursive(QTreeWidgetItem& item)
{
    item.setSelected(true);

    const auto& object = BObject::ref(toHandle(&item));
    for (size_t i = 0; i < object.childrenCount(); ++i)
    {
        if (auto* subitem = toItem(object.childAt(i)))
            selectRecursive(*subitem);
    }
}

BObjectHandle BHierarchyTreeWidget::toHandleImpl(QTreeWidgetItem* item)
{
    return item ? item->data(0, s_objectRole).value<BObjectHandle>() : BObjectHandle{};
}

} // namespace bevel
