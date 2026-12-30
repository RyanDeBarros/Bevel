#pragma once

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
    void itemMoved(QTreeWidgetItem& item, QTreeWidgetItem* newParent, size_t newIndex);

protected:
    void dropEvent(QDropEvent* event) override;
};

} // namespace bevel
