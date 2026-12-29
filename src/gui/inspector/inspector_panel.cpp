#include "gui/inspector/inspector_panel.hpp"

#include "gui/inspector/object_info_tab.hpp"

#include "core/objects/object.hpp"

#include <generated/icons.hpp>
#include <generated/locale/en.hpp>
#include <generated/styles/sheets.hpp>

#include <QHBoxLayout>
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
    controlsLayout->addStretch();

    m_lockButton = new QToolButton();
    m_lockButton->setCheckable(true);
    m_lockButton->setChecked(false);
    lockObjectToggled(false);
    m_lockButton->setStyleSheet(sheets::load(sheets::ToolButton::NoCheckedOverlay));
    connect(m_lockButton, &QToolButton::toggled, this, &BInspectorPanel::lockObjectToggled);
    m_lockButton->setToolTip(en::load(en::Inspector::LockObject));
    controlsLayout->addWidget(m_lockButton);

    layout->addLayout(controlsLayout);

    m_tabWidget = new QTabWidget();
    m_tabWidget->setTabPosition(QTabWidget::West);
    layout->addWidget(m_tabWidget, 1);

    m_objectInfoTab = new BObjectInfoTab();
    connect(m_objectInfoTab, &BObjectInfoTab::nameChanged, this, &BInspectorPanel::nameChanged);
    connect(m_objectInfoTab, &BObjectInfoTab::transformChanged, this, &BInspectorPanel::transformChanged);
    int objectInfoIndex = m_tabWidget->addTab(m_objectInfoTab, icons::load(icons::PropertiesRotated), {});
    m_tabWidget->setTabToolTip(objectInfoIndex, en::load(en::Inspector::ObjectInfoTab));
}

void BInspectorPanel::selectObject(BEntityHandle<BObject> handle)
{
    if (m_lockButton->isChecked())
        return;

    m_handle = handle;
    m_tabWidget->setDisabled(!BObject::exists(handle));

    m_objectInfoTab->selectObject(handle);
}

void BInspectorPanel::lockObjectToggled(bool locked)
{
    m_lockButton->setIcon(locked ? icons::load(icons::Lock) : icons::load(icons::LockOpen));
}

} // namespace bevel
