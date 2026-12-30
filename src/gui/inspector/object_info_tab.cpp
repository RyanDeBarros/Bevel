#include "gui/inspector/object_info_tab.hpp"

#include "gui/separators.hpp"

#include "core/objects/object.hpp"

#include <generated/strings.hpp>

#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QTabWidget>

namespace bevel
{

BObjectInfoTab::BObjectInfoTab(QWidget* parent)
    : QWidget(parent)
{
    new QVBoxLayout(this);
    selectObject({});
}

void BObjectInfoTab::selectObject(BEntityHandle<BObject> handle)
{
    auto* object = BObject::ptr(handle);

    m_handle = handle;

    delete m_container;
    m_container = new QWidget();

    layout()->addWidget(m_container);
    if (!object)
        return;

    auto* form = new QFormLayout(m_container);

    form->addRow(new QLabel(QStringLiteral("<b>%1</b>").arg(str::load(str::Inspector::ObjectInfo::Header::General))));

    m_nameEdit = new QLineEdit();
    m_nameEdit->setText(object->name());
    connect(m_nameEdit, &QLineEdit::textChanged, this, &BObjectInfoTab::myNameChanged);
    form->addRow(str::load(str::Inspector::ObjectInfo::Name), m_nameEdit);

    addSeparator(*form);

    form->addRow(new QLabel(QStringLiteral("<b>%1</b>").arg(str::load(str::Inspector::ObjectInfo::Header::Transform))));

    auto* positionLayout = new QHBoxLayout();

    m_translationX = new QDoubleSpinBox();
    m_translationX->setRange(-1'000'000., 1'000'000.);
    m_translationX->setDecimals(2);
    m_translationX->setSingleStep(0.1);
    m_translationX->setValue(object->transform().translation.x());
    connect(m_translationX, &QDoubleSpinBox::valueChanged, this, &BObjectInfoTab::myTransformChanged);
    positionLayout->addWidget(m_translationX);

    m_translationY = new QDoubleSpinBox();
    m_translationY->setRange(-1'000'000., 1'000'000.);
    m_translationY->setDecimals(2);
    m_translationY->setSingleStep(0.1);
    m_translationY->setValue(object->transform().translation.y());
    connect(m_translationY, &QDoubleSpinBox::valueChanged, this, &BObjectInfoTab::myTransformChanged);
    positionLayout->addWidget(m_translationY);

    form->addRow(str::load(str::Inspector::ObjectInfo::Translation), positionLayout);

    m_rotation = new QDoubleSpinBox();
    m_rotation->setRange(-1'000'000., 1'000'000.);
    m_rotation->setDecimals(2);
    m_rotation->setSingleStep(90.);
    m_rotation->setValue(qRadiansToDegrees(object->transform().rotation));
    connect(m_rotation, &QDoubleSpinBox::valueChanged, this, &BObjectInfoTab::myTransformChanged);
    form->addRow(str::load(str::Inspector::ObjectInfo::Rotation), m_rotation);

    auto* scaleLayout = new QHBoxLayout();

    m_scaleX = new QDoubleSpinBox();
    m_scaleX->setRange(-1'000'000., 1'000'000.);
    m_scaleX->setDecimals(2);
    m_scaleX->setSingleStep(0.1);
    m_scaleX->setValue(object->transform().scale.x());
    connect(m_scaleX, &QDoubleSpinBox::valueChanged, this, &BObjectInfoTab::myTransformChanged);
    scaleLayout->addWidget(m_scaleX);

    m_scaleY = new QDoubleSpinBox();
    m_scaleY->setRange(-1'000'000., 1'000'000.);
    m_scaleY->setDecimals(2);
    m_scaleY->setSingleStep(0.1);
    m_scaleY->setValue(object->transform().scale.y());
    connect(m_scaleY, &QDoubleSpinBox::valueChanged, this, &BObjectInfoTab::myTransformChanged);
    scaleLayout->addWidget(m_scaleY);

    form->addRow(str::load(str::Inspector::ObjectInfo::Scale), scaleLayout);
}

void BObjectInfoTab::myNameChanged(const QString& name) const
{
    auto* object = BObject::ptr(m_handle);
    if (!object)
        return;

    object->overrideName(name);
    Q_EMIT nameChanged();
}

void BObjectInfoTab::myTransformChanged() const
{
    auto* object = BObject::ptr(m_handle);
    if (!object)
        return;

    object->transform().translation = {
        static_cast<float>(m_translationX->value()),
        static_cast<float>(m_translationY->value())
    };

    object->transform().rotation = qDegreesToRadians(m_rotation->value());
    
    object->transform().scale = {
        static_cast<float>(m_scaleX->value()),
        static_cast<float>(m_scaleY->value())
    };

    Q_EMIT transformChanged();
}

} // namespace bevel
