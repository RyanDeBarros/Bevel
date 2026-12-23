#pragma once

#include <QMainWindow>

class QDockWidget;

namespace bevel
{

class BMainWindow
    : public QMainWindow
{
public:
    explicit BMainWindow(QWidget* parent = nullptr);

private:
    void createPanels();
    void createMenuBar();
    QDockWidget* createPanelDock(const QString& title, QWidget* panel);
    void connectPanels() const;

private:
    std::vector<QDockWidget*> m_panelDocks;
};

} // namespace bevel
