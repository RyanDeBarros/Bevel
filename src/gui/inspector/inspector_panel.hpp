#pragma once

#include "core/handle.hpp"

#include <QWidget>

class QLineEdit;

namespace bevel
{

class BObject;

class BInspectorPanel
    : public QWidget
{
    Q_OBJECT;

public:
    explicit BInspectorPanel(QWidget* parent = nullptr);

Q_SIGNALS:
    void updateHierarchy() const;

public:
    void selectObject(BEntityHandle<BObject> handle);

private:
    void nameChanged(const QString& name) const;

private:
    BEntityHandle<BObject> m_handle;

    QLineEdit* m_nameEdit = nullptr;
};

} // namespace bevel
