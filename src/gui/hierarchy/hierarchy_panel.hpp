#pragma once

#include "core/handle.hpp"

#include <QWidget>

#include <unordered_set>

class QTreeWidget;
class QTreeWidgetItem;

namespace bevel
{

class BDocument;
class BObject;

class BHierarchyPanel
    : public QWidget
{
public:
    explicit BHierarchyPanel(QWidget* parent = nullptr);

    void updateTree(const BDocument& document);

private:
    void addObjectToTree(
        BEntityHandle<BObject> handle,
        QTreeWidgetItem* item,
        const std::unordered_set<BEntityHandle<BObject>>& expandedObjects);

    void buildExpandedObjectsSet(
        QTreeWidgetItem* item,
        std::unordered_set<BEntityHandle<BObject>>& expandedObjects);

private:
    QTreeWidget* m_tree = nullptr;
};

} // namespace bevel
