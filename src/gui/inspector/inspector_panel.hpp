#pragma once

#include "core/handle.hpp"

#include <QWidget>

class QTabWidget;

namespace bevel
{

class BObject;
class BObjectInfoTab;

class BInspectorPanel
    : public QWidget
{
    Q_OBJECT;

public:
    explicit BInspectorPanel(QWidget* parent = nullptr);

Q_SIGNALS:
    void nameChanged() const;
    void transformChanged() const;

public:
    void selectObject(BEntityHandle<BObject> handle);

private:
    BEntityHandle<BObject> m_handle;

    QTabWidget* m_tabWidget = nullptr;
    BObjectInfoTab* m_objectInfoTab = nullptr;
};

} // namespace bevel
