#include "gui/inspector/inspector_panel.hpp"

#include "gui/inspector/object_info_tab.hpp"

#include "core/objects/object.hpp"

#include <generated/icons.hpp>
#include <generated/locale/en.hpp>

#include <QTabWidget>
#include <QVBoxLayout>

namespace bevel
{

BInspectorPanel::BInspectorPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    m_tabWidget = new QTabWidget();
    m_tabWidget->setTabPosition(QTabWidget::West);
    layout->addWidget(m_tabWidget, 1);

    m_objectInfoTab = new BObjectInfoTab();
    int objectInfoIndex = m_tabWidget->addTab(m_objectInfoTab, icons::load(icons::PropertiesRotated), {});
    m_tabWidget->setTabToolTip(objectInfoIndex, en::load(en::Inspector::ObjectInfoTab));

    connect(m_objectInfoTab, &BObjectInfoTab::nameChanged, this, &BInspectorPanel::nameChanged);
    connect(m_objectInfoTab, &BObjectInfoTab::transformChanged, this, &BInspectorPanel::transformChanged);
}

void BInspectorPanel::selectObject(BEntityHandle<BObject> handle)
{
    m_handle = handle;
    m_tabWidget->setDisabled(!BObject::exists(handle));

    m_objectInfoTab->selectObject(handle);
}

} // namespace bevel
