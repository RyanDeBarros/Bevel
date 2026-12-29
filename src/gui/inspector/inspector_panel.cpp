#include "gui/inspector/inspector_panel.hpp"

#include "core/objects/object.hpp"

#include <generated/locale/en.hpp>

#include <QFormLayout>
#include <QLineEdit>

namespace bevel
{

BInspectorPanel::BInspectorPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* form = new QFormLayout(this);

    m_nameEdit = new QLineEdit();
    m_nameEdit->setDisabled(true);
    form->addRow(en::load(en::Inspector::Name), m_nameEdit);

    connect(m_nameEdit, &QLineEdit::textChanged, this, &BInspectorPanel::nameChanged);
}

void BInspectorPanel::selectObject(BEntityHandle<BObject> handle)
{
    auto* object = BObject::ptr(handle);

    m_handle = handle;
    m_nameEdit->setDisabled(object == nullptr);

    if (!object)
        return;

    QSignalBlocker blocker(m_nameEdit);
    m_nameEdit->setText(object->name());
}

void BInspectorPanel::nameChanged(const QString& name) const
{
    auto* object = BObject::ptr(m_handle);
    if (!object)
        return;

    object->overrideName(name);
    Q_EMIT updateHierarchy();
}

} // namespace bevel
