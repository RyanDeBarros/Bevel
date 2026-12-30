#include "gui/inspector/inspector_panel.hpp"

#include "gui/inspector/object_info_tab.hpp"

#include "core/objects/object.hpp"
#include "core/objects/object_type.hpp"

#include <generated/icons.hpp>
#include <generated/strings.hpp>
#include <generated/sheets.hpp>

#include <QHBoxLayout>
#include <QLabel>
#include <QTabWidget>
#include <QToolButton>
#include <QVBoxLayout>

namespace bevel
{

BInspectorPanel::BInspectorPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    auto* controlsLayout = new QHBoxLayout();

    m_typeIcon = new QToolButton();
    m_typeIcon->hide();
    m_typeIcon->setAutoRaise(true);
    m_typeIcon->setEnabled(false);
    controlsLayout->addWidget(m_typeIcon);

    m_typeLabel = new QLabel();
    m_typeLabel->hide();
    QFont font = m_typeLabel->font();
    font.setBold(true);
    m_typeLabel->setFont(font);
    controlsLayout->addWidget(m_typeLabel);
    
    controlsLayout->addStretch();

    m_lockButton = new QToolButton();
    m_lockButton->setCheckable(true);
    m_lockButton->setChecked(false);
    lockObjectToggled(false);
    m_lockButton->setStyleSheet(sheets::load(sheets::ToolButton::NoCheckedOverlay));
    connect(m_lockButton, &QToolButton::toggled, this, &BInspectorPanel::lockObjectToggled);
    m_lockButton->setToolTip(str::load(str::Inspector::LockObject));
    controlsLayout->addWidget(m_lockButton);

    layout->addLayout(controlsLayout);

    m_tabWidget = new QTabWidget();
    m_tabWidget->setTabPosition(QTabWidget::West);
    layout->addWidget(m_tabWidget, 1);

    m_objectInfoTab = new BObjectInfoTab();
    connect(m_objectInfoTab, &BObjectInfoTab::nameChanged, this, &BInspectorPanel::nameChanged);
    connect(m_objectInfoTab, &BObjectInfoTab::transformChanged, this, &BInspectorPanel::transformChanged);
    int objectInfoIndex = m_tabWidget->addTab(m_objectInfoTab, icons::load(icons::PropertiesRotated), {});
    m_tabWidget->setTabToolTip(objectInfoIndex, str::load(str::Inspector::ObjectInfoTab));
}

void BInspectorPanel::selectObject(BEntityHandle<BObject> handle)
{
    if (m_lockButton->isChecked())
        return;

    m_handle = handle;
    m_tabWidget->setDisabled(!BObject::exists(handle));

    if (BObject* object = BObject::ptr(handle))
    {
        m_typeIcon->setIcon(objectTypeIcon(object->type()));
        m_typeIcon->show();
        m_typeLabel->setText(objectTypeName(object->type()));
        m_typeLabel->show();
    }
    else
    {
        m_typeIcon->hide();
        m_typeLabel->hide();
    }

    m_objectInfoTab->selectObject(handle);
}

void BInspectorPanel::lockObjectToggled(bool locked)
{
    m_lockButton->setIcon(locked ? icons::load(icons::Lock) : icons::load(icons::LockOpen));
}

} // namespace bevel
