#include <gui/main_window.hpp>

#include <QDockWidget>
#include <QMenuBar>
#include <QScreen>
#include <QStatusBar>

#include <generated/locale/en.hpp>
#include <generated/styles/sheets.hpp>

namespace bevel
{

BMainWindow::BMainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Bevel");
    resize(1920, 1080);
    move(screen()->geometry().center() - frameGeometry().center());

    setDockNestingEnabled(true);
    setDockOptions(AnimatedDocks | AllowTabbedDocks | AllowNestedDocks);

    createPanels();
    createMenuBar();
    connectPanels();

    statusBar()->showMessage(en::loadString(en::MainWindow::Ready));

    setStyleSheet(sheets::loadStyleSheet(sheets::MainWindow));
}

void BMainWindow::createPanels()
{
    auto* viewportPanel = new QWidget();
    auto* viewportDock = createPanelDock(
        en::loadString(en::MainWindow::Viewport),
        viewportPanel);

    auto* inspectorPanel = new QWidget();
    auto* inspectorDock = createPanelDock(
        en::loadString(en::MainWindow::Inspector),
        inspectorPanel);

    auto* hierarchyPanel = new QWidget();
    auto* hierarchyDock = createPanelDock(
        en::loadString(en::MainWindow::Hierarchy),
        hierarchyPanel);

    splitDockWidget(hierarchyDock, viewportDock, Qt::Horizontal);
    splitDockWidget(viewportDock, inspectorDock, Qt::Horizontal);

    resizeDocks({ hierarchyDock, viewportDock, inspectorDock }, { 320, 1280, 320 }, Qt::Horizontal);
}

void BMainWindow::createMenuBar()
{
    auto* window_menu = menuBar()->addMenu(en::loadString(en::MainWindow::Menu::Window));

    for (auto* dock : m_panelDocks)
        window_menu->addAction(dock->toggleViewAction());
}

QDockWidget* BMainWindow::createPanelDock(const QString& title, QWidget* panel)
{
    auto* dock = new QDockWidget(title, this);

    dock->setAllowedAreas(Qt::AllDockWidgetAreas);
    dock->setFeatures(
        QDockWidget::DockWidgetClosable |
        QDockWidget::DockWidgetMovable |
        QDockWidget::DockWidgetFloatable);

    dock->setWidget(panel);

    addDockWidget(Qt::LeftDockWidgetArea, dock);
    m_panelDocks.push_back(dock);

    return dock;
}

void BMainWindow::connectPanels() const
{
}

} // namespace bevel
