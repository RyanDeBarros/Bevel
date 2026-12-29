#include "gui/main_window.hpp"

#include "core/document.hpp"

#include "gui/viewport/viewport_panel.hpp"
#include "gui/viewport/viewport.hpp"

#include "gui/hierarchy/hierarchy_panel.hpp"

#include "gui/inspector/inspector_panel.hpp"

#include <QDockWidget>
#include <QDropEvent>
#include <QMenuBar>
#include <QMimeData>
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

    statusBar()->showMessage(en::load(en::MainWindow::Ready));

    setStyleSheet(sheets::load(sheets::MainWindow));
}

BMainWindow::~BMainWindow() = default;

void BMainWindow::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasUrls())
        event->acceptProposedAction();
    else
        event->ignore();
}

void BMainWindow::dropEvent(QDropEvent* event)
{
    if (!event->mimeData()->hasUrls())
        return;

    for (const QUrl& url : event->mimeData()->urls())
    {
        if (!url.isLocalFile())
            continue;

        QString file = url.toLocalFile();

        if (file.endsWith(QStringLiteral(".bmp"), Qt::CaseInsensitive)
            || file.endsWith(QStringLiteral(".png"), Qt::CaseInsensitive)
            || file.endsWith(QStringLiteral(".jpg"), Qt::CaseInsensitive)
            || file.endsWith(QStringLiteral(".jpeg"), Qt::CaseInsensitive))
        {
            m_document->fileDropped(BFileKind::RasterImage, file);
        }
        else if (file.endsWith(QStringLiteral(".svg"), Qt::CaseInsensitive))
        {
            m_document->fileDropped(BFileKind::SvgImage, file);
        }
    }
}

void BMainWindow::createPanels()
{
    m_viewportPanel = new BViewportPanel();
    auto* viewportDock = createPanelDock(
        en::load(en::MainWindow::Viewport),
        m_viewportPanel);

    m_hierarchyPanel = new BHierarchyPanel();
    auto* hierarchyDock = createPanelDock(
        en::load(en::MainWindow::Hierarchy),
        m_hierarchyPanel);

    m_inspectorPanel = new BInspectorPanel();
    auto* inspectorDock = createPanelDock(
        en::load(en::MainWindow::Inspector),
        m_inspectorPanel);

    splitDockWidget(hierarchyDock, viewportDock, Qt::Horizontal);
    splitDockWidget(viewportDock, inspectorDock, Qt::Horizontal);

    resizeDocks({ hierarchyDock, viewportDock, inspectorDock }, { 320, 1280, 320 }, Qt::Horizontal);
}

void BMainWindow::createMenuBar()
{
    auto* window_menu = menuBar()->addMenu(en::load(en::MainWindow::Menu::Window));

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
    connect(
        m_hierarchyPanel,
        &BHierarchyPanel::objectSelected,
        m_inspectorPanel,
        &BInspectorPanel::selectObject);

    connect(
        m_hierarchyPanel,
        &BHierarchyPanel::objectMoved,
        this,
        [this](BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex) {
            m_document->moveHandle(handle, parentHandle, newIndex);
            m_viewportPanel->viewport().update(*m_document);
        });

    connect(
        m_document.get(),
        &BDocument::hierarchyChanged,
        m_hierarchyPanel,
        &BHierarchyPanel::rebuildTree);

    connect(
        m_document.get(),
        &BDocument::hierarchyChanged,
        &m_viewportPanel->viewport(),
        qOverload<const BDocument&>(&BViewport::update));

    connect(
        m_inspectorPanel,
        &BInspectorPanel::nameChanged,
        m_hierarchyPanel,
        &BHierarchyPanel::syncTreeItems);

    connect(
        m_inspectorPanel,
        &BInspectorPanel::transformChanged,
        &m_viewportPanel->viewport(),
        qOverload<>(&BViewport::update));

    Q_EMIT m_document->hierarchyChanged(*m_document);
}

} // namespace bevel
