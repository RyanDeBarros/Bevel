#pragma once

#include "core/gc/handle.hpp"

#include <QWidget>

#include <unordered_set>

class QTreeWidget;
class QTreeWidgetItem;

namespace bevel
{

class BDocument;
class BHierarchyTreeWidget;

class BHierarchyPanel
    : public QWidget
{
public:
    explicit BHierarchyPanel(BDocument& document, QWidget* parent = nullptr);

public:
    BHierarchyTreeWidget* tree();

private:
    BDocument& m_document;
    BHierarchyTreeWidget* m_tree = nullptr;
};

} // namespace bevel
