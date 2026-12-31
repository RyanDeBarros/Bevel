#pragma once

#include "core/gc/handle.hpp"

#include <QWidget>

class QDoubleSpinBox;
class QFormLayout;
class QLineEdit;

namespace bevel
{

class BObject;

class BObjectInfoTab
    : public QWidget
{
    Q_OBJECT;

public:
    explicit BObjectInfoTab(QWidget* parent = nullptr);

Q_SIGNALS:
    void nameChanged() const;
    void transformChanged() const;

public:
    void selectObject(BEntityHandle<BObject> handle);

private:
    void myNameChanged(const QString& name) const;
    void myTransformChanged() const;

private:
    BEntityHandle<BObject> m_handle;

    QWidget* m_container = nullptr;

    QLineEdit* m_nameEdit = nullptr;

    QDoubleSpinBox* m_translationX;
    QDoubleSpinBox* m_translationY;
    QDoubleSpinBox* m_rotation;
    QDoubleSpinBox* m_scaleX;
    QDoubleSpinBox* m_scaleY;
};


} // namespace bevel
