#pragma once

#include <QDialog>

class QDialogButtonBox;
class QListWidget;
class QListWidgetItem;

namespace bevel
{

enum class BObjectType;

class BNewObjectDialog
    : public QDialog
{
public:
    explicit BNewObjectDialog(QWidget* parent = nullptr);

    BObjectType selectedType() const;

private:
    void addObjectType(BObjectType type);

    void onSelectionChanged();
    void onItemDoubleClicked(QListWidgetItem* item);
    void onAccepted();

private:
    BObjectType m_selectedType;

    QListWidget* m_listWidget = nullptr;
    QDialogButtonBox* m_buttonBox = nullptr;
};

} // namespace bevel
