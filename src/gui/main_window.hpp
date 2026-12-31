#pragma once

#include "core/gc/handle.hpp"

#include <QMainWindow>

#include <memory>

class QDockWidget;

namespace bevel
{

class BDocument;
class BObject;

class BViewportPanel;
class BHierarchyPanel;
class BInspectorPanel;

class BMainWindow
    : public QMainWindow
{
public:
    explicit BMainWindow(QWidget* parent = nullptr);
    ~BMainWindow();

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    void createPanels();
    void createMenuBar();
    QDockWidget* createPanelDock(const QString& title, QWidget* panel);
    void connectPanels();

    void openFile();
    void openFileImpl(const QString& file);

    void objectMoved(BEntityHandle<BObject> handle, BEntityHandle<BObject> parentHandle, size_t newIndex);

private:
    std::vector<QDockWidget*> m_panelDocks;
    BViewportPanel* m_viewportPanel = nullptr;
    BHierarchyPanel* m_hierarchyPanel = nullptr;
    BInspectorPanel* m_inspectorPanel = nullptr;

    std::unique_ptr<BDocument> m_document;
};

} // namespace bevel
