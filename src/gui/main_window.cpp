#include "gui/main_window.hpp"

#include "gui/viewport/viewport_panel.hpp"
#include "gui/viewport/viewport.hpp"

#include "gui/hierarchy/hierarchy_panel.hpp"
#include "gui/hierarchy/hierarchy_tree_widget.hpp"

#include "gui/inspector/inspector_panel.hpp"

#include "core/gc/document.hpp"

#include "util/gui_state.hpp"

#include <QDockWidget>
#include <QDropEvent>
#include <QFileDialog>
#include <QMenuBar>
#include <QMimeData>
#include <QScreen>
#include <QStatusBar>

#include <generated/gui_state.hpp>
#include <generated/strings.hpp>
#include <generated/sheets.hpp>

namespace bevel
{

BMainWindow::BMainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    m_document = std::make_unique<BDocument>();

    setWindowTitle(str::load(str::Bevel));
    resize(1920, 1080);
    move(screen()->geometry().center() - frameGeometry().center());

    setDockNestingEnabled(true);
    setDockOptions(AnimatedDocks | AllowTabbedDocks | AllowNestedDocks);

    createPanels();
    createMenuBar();
    connectPanels();

    statusBar()->showMessage(str::load(str::MainWindow::Ready));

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

        openFileImpl(url.toLocalFile());
    }
}

void BMainWindow::createPanels()
{
    m_viewportPanel = new BViewportPanel();
    auto* viewportDock = createPanelDock(
        str::load(str::MainWindow::Viewport),
        m_viewportPanel);

    m_hierarchyPanel = new BHierarchyPanel();
    auto* hierarchyDock = createPanelDock(
        str::load(str::MainWindow::Hierarchy),
        m_hierarchyPanel);

    m_inspectorPanel = new BInspectorPanel();
    auto* inspectorDock = createPanelDock(
        str::load(str::MainWindow::Inspector),
        m_inspectorPanel);

    splitDockWidget(hierarchyDock, viewportDock, Qt::Horizontal);
    splitDockWidget(viewportDock, inspectorDock, Qt::Horizontal);

    resizeDocks({ hierarchyDock, viewportDock, inspectorDock }, { 320, 1280, 320 }, Qt::Horizontal);
}

void BMainWindow::createMenuBar()
{
    auto* file_menu = menuBar()->addMenu(str::load(str::MainWindow::Menu::File));
    file_menu->addAction(
        str::load(str::Action::OpenFile),
        QKeySequence(Qt::CTRL | Qt::Key_O),
        this,
        &BMainWindow::openFile);

    auto* scene_menu = menuBar()->addMenu(str::load(str::MainWindow::Menu::Scene));
    scene_menu->addAction(
        str::load(str::Action::Object::New),
        m_document.get(),
        qOverload<>(&BDocument::newObject));

    auto* window_menu = menuBar()->addMenu(str::load(str::MainWindow::Menu::Window));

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
    connect(m_hierarchyPanel, &BHierarchyPanel::objectSelected, m_inspectorPanel, &BInspectorPanel::selectObject);
    
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::objectMoved, this, &BMainWindow::objectMoved);

    connect(m_hierarchyPanel->tree(), qOverload<>(&BHierarchyTreeWidget::newObject),
        m_document.get(), qOverload<>(&BDocument::newObject));
    connect(m_hierarchyPanel->tree(), qOverload<>(&BHierarchyTreeWidget::pasteObject),
        m_document.get(), qOverload<>(&BDocument::pasteObject));
    connect(m_hierarchyPanel->tree(), qOverload<BObjectHandle>(&BHierarchyTreeWidget::newObject),
        m_document.get(), qOverload<BObjectHandle>(&BDocument::newObject));
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::copyObject,
        m_document.get(), &BDocument::copyObject);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::cutObject,
        m_document.get(), &BDocument::cutObject);
    connect(m_hierarchyPanel->tree(), qOverload<BObjectHandle>(&BHierarchyTreeWidget::pasteObject),
        m_document.get(), qOverload<BObjectHandle>(&BDocument::pasteObject));
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::duplicateObject,
        m_document.get(), &BDocument::duplicateObject);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::deleteObject,
        m_document.get(), &BDocument::deleteObject);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::deleteObjectRecursive,
        m_document.get(), &BDocument::deleteObjectRecursive);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::copyObjects,
        m_document.get(), &BDocument::copyObjects);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::cutObjects,
        m_document.get(), &BDocument::cutObjects);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::duplicateObjects,
        m_document.get(), &BDocument::duplicateObjects);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::deleteObjects,
        m_document.get(), &BDocument::deleteObjects);
    connect(m_hierarchyPanel->tree(), &BHierarchyTreeWidget::deleteObjectsRecursive,
        m_document.get(), &BDocument::deleteObjectsRecursive);
    
    connect(m_document.get(), &BDocument::hierarchyChanged, m_hierarchyPanel, &BHierarchyPanel::rebuildTree);
    connect(m_document.get(), &BDocument::selectObject, m_hierarchyPanel, &BHierarchyPanel::selectObject);
    connect(m_document.get(), &BDocument::selectObjects, m_hierarchyPanel, &BHierarchyPanel::selectObjects);
    
    connect(m_document.get(), &BDocument::hierarchyChanged,
        &m_viewportPanel->viewport(), qOverload<const BDocument&>(&BViewport::update));

    connect(m_inspectorPanel, &BInspectorPanel::nameChanged, m_hierarchyPanel, &BHierarchyPanel::syncTreeItems);

    connect(m_inspectorPanel, &BInspectorPanel::transformChanged,
        &m_viewportPanel->viewport(), qOverload<>(&BViewport::update));

    Q_EMIT m_document->hierarchyChanged(*m_document);
}

void BMainWindow::openFile()
{
    BGuiState gs;
    const auto key = gui_state::load(gui_state::FileIO::LastDirectory);

    QStringList files = QFileDialog::getOpenFileNames(
        this,
        str::load(str::Action::OpenFile),
        gs.value(key, QString()).value<QString>());

    if (!files.empty())
        gs.setValue(key, QFileInfo(files.last()).absolutePath());

    for (const QString& file : files)
        openFileImpl(file);
}

void BMainWindow::openFileImpl(const QString& file)
{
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

void BMainWindow::objectMoved(BObjectHandle handle, BObjectHandle parentHandle, size_t newIndex)
{
    {
        QSignalBlocker block(m_document.get());
        m_document->moveObject(handle, parentHandle, newIndex);
    }

    m_viewportPanel->viewport().update(*m_document);
}

} // namespace bevel
