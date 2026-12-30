#include "gui/dialogs/new_object_dialog.hpp"

#include "core/objects/object_type.hpp"

#include <generated/strings.hpp>
#include <generated/sheets.hpp>

#include <QDialogButtonBox>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

namespace bevel
{

static const Qt::ItemDataRole k_typeRole = Qt::UserRole;

BNewObjectDialog::BNewObjectDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(str::load(str::Dialogs::NewObject));
    setMinimumSize(600, 400);

    auto* layout = new QVBoxLayout(this);

    m_listWidget = new QListWidget();
    m_listWidget->setSelectionMode(QListWidget::SingleSelection);
    m_listWidget->setStyleSheet(sheets::load(sheets::ListWidget::ObjectType));
    layout->addWidget(m_listWidget);

    addObjectType(BObjectType::Default);
    addObjectType(BObjectType::Image);
    addObjectType(BObjectType::Svg);
    addObjectType(BObjectType::Rasterizer);

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addWidget(m_buttonBox);

    connect(
        m_listWidget,
        &QListWidget::itemSelectionChanged,
        this,
        &BNewObjectDialog::onSelectionChanged);

    connect(
        m_listWidget,
        &QListWidget::itemDoubleClicked,
        this,
        &BNewObjectDialog::onItemDoubleClicked);

    connect(
        m_buttonBox,
        &QDialogButtonBox::accepted,
        this,
        &BNewObjectDialog::onAccepted);

    connect(
        m_buttonBox,
        &QDialogButtonBox::rejected,
        this,
        &BNewObjectDialog::reject);

    onSelectionChanged();
}

BObjectType BNewObjectDialog::selectedType() const
{
    return m_selectedType;
}

void BNewObjectDialog::addObjectType(BObjectType type)
{
    auto* item = new QListWidgetItem(m_listWidget);

    item->setIcon(objectTypeIcon(type));
    item->setData(k_typeRole, QVariant::fromValue(type));

    auto* widget = new QWidget(m_listWidget);
    auto* layout = new QVBoxLayout(widget);

    auto* name = new QLabel(objectTypeName(type));
    QFont nameFont = name->font();
    nameFont.setBold(true);
    name->setFont(nameFont);
    layout->addWidget(name);

    auto* description = new QLabel(objectTypeDescription(type));
    description->setWordWrap(true);
    QFont descriptionFont = description->font();
    descriptionFont.setItalic(true);
    description->setFont(descriptionFont);
    layout->addWidget(description);

    item->setSizeHint(widget->sizeHint());
    m_listWidget->setItemWidget(item, widget);
}

void BNewObjectDialog::onSelectionChanged()
{
    m_buttonBox->button(QDialogButtonBox::Ok)->setEnabled(
        !m_listWidget->selectedItems().isEmpty());
}

void BNewObjectDialog::onItemDoubleClicked(QListWidgetItem* item)
{
    if (item)
        onAccepted();
}

void BNewObjectDialog::onAccepted()
{
    if (QListWidgetItem* item = m_listWidget->currentItem())
    {
        m_selectedType = item->data(k_typeRole).value<BObjectType>();
        accept();
    }
}

} // namespace bevel
