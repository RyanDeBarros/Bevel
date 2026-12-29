#include "gui/inspector/object_info_tab.hpp"

#include "core/objects/object.hpp"

#include <generated/locale/en.hpp>

#include <QFormLayout>
#include <QLineEdit>
#include <QTabWidget>

namespace bevel
{

BObjectInfoTab::BObjectInfoTab(QWidget* parent)
    : QWidget(parent)
{
    auto* form = new QFormLayout(this);

    m_nameEdit = new QLineEdit();
    m_nameEdit->setDisabled(true);
    form->addRow(en::load(en::Inspector::ObjectInfo::Name), m_nameEdit);

    connect(m_nameEdit, &QLineEdit::textChanged, this, qOverload<const QString&>(&BObjectInfoTab::nameChanged));
}

void BObjectInfoTab::selectObject(BEntityHandle<BObject> handle)
{
    auto* object = BObject::ptr(handle);

    m_handle = handle;
    m_nameEdit->setDisabled(object == nullptr);

    if (!object)
        return;

    QSignalBlocker blocker(m_nameEdit);
    m_nameEdit->setText(object->name());
}

void BObjectInfoTab::nameChanged(const QString& name) const
{
    auto* object = BObject::ptr(m_handle);
    if (!object)
        return;

    object->overrideName(name);
    Q_EMIT nameChanged();
}

} // namespace bevel
