#pragma once

#include "core/gc/handle.hpp"

#include <QWidget>

class QLabel;
class QTabWidget;
class QToolButton;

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
    void lockObjectToggled(bool locked);

private:
    BEntityHandle<BObject> m_handle;
    
    QToolButton* m_typeIcon = nullptr;
    QLabel* m_typeLabel = nullptr;
    QToolButton* m_lockButton = nullptr;

    QTabWidget* m_tabWidget = nullptr;
    BObjectInfoTab* m_objectInfoTab = nullptr;
};

} // namespace bevel
