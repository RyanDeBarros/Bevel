#pragma once

#include <QWidget>

namespace bevel
{

class BObject;

class BHierarchyPanel
    : public QWidget
{
    Q_OBJECT;

public:
    explicit BHierarchyPanel(QWidget* parent = nullptr);

signals:
    void objectSelected(BObject* object);
};

} // namespace bevel
