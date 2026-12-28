#include "gui/main_window.hpp"

#include "core/objects/document.hpp"
#include "core/objects/image_object.hpp"

#include "gui/viewport/viewport_panel.hpp"
#include "gui/viewport/viewport.hpp"

#include "gui/hierarchy/hierarchy_panel.hpp"

#include "gui/inspector/inspector_panel.hpp"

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
    m_document = std::make_unique<BDocument>();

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

BMainWindow::~BMainWindow() = default;

void BMainWindow::createPanels()
{
    m_viewportPanel = new BViewportPanel();
    auto* viewportDock = createPanelDock(
        en::loadString(en::MainWindow::Viewport),
        m_viewportPanel);

    m_hierarchyPanel = new BHierarchyPanel();
    auto* hierarchyDock = createPanelDock(
        en::loadString(en::MainWindow::Hierarchy),
        m_hierarchyPanel);

    m_inspectorPanel = new BInspectorPanel();
    auto* inspectorDock = createPanelDock(
        en::loadString(en::MainWindow::Inspector),
        m_inspectorPanel);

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

void BMainWindow::connectPanels()
{
    connect(m_hierarchyPanel, &BHierarchyPanel::objectSelected, m_inspectorPanel, &BInspectorPanel::inspectObject);

    connect(&m_viewportPanel->viewport(), &BViewport::imageDropped, this, &BMainWindow::imageDropped);

    m_viewportPanel->viewport().followDocument(*m_document);
}

void BMainWindow::imageDropped(const QString& file)
{
    auto [handle, object] = m_document->objectPool().add<BImageObject>();
    object->load(file);

    // TODO add to tree instead of setting root
    m_document->setObjectRoot(handle);
}

} // namespace bevel
