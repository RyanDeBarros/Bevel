#pragma once

#include <QWidget>

namespace bevel
{

class BObject;

class BInspectorPanel
    : public QWidget
{
public:
    explicit BInspectorPanel(QWidget* parent = nullptr);

    void inspectObject(BObject* object);
};

} // namespace bevel
