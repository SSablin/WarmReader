#pragma once

#include <QList>
#include <QMainWindow>
#include <QSet>

#include <optional>

#include "pdf/fz.h"

class QAction;
class QLabel;
class QScrollArea;
class QVBoxLayout;
class QWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    void openPath(const QString& path);

protected:
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void openFile();
    void previousPage();
    void nextPage();

private:
    void showMessage(const QString& text);
    void clearPages();
    void resetPages();
    void scheduleRenderVisiblePages();
    void renderVisiblePages();
    void renderPageAt(int pageIndex);
    bool isPageVisible(QLabel* label) const;
    void goToPage(int pageIndex);
    void updatePageActions();
    void zoomPage(float zoom);
    void zoomPageUp();
    void zoomPageDown();

    QAction* m_zoomPageUpAction = nullptr;
    QAction* m_zoomPageDownAction = nullptr;
    QAction* m_zoomResetAction = nullptr;
    QAction* m_prevPageAction = nullptr;
    QAction* m_nextPageAction = nullptr;
    QScrollArea* m_scrollArea = nullptr;
    QWidget* m_pagesContainer = nullptr;
    QVBoxLayout* m_pagesLayout = nullptr;
    QList<QLabel*> m_pageLabels;
    QSet<int> m_renderedPages;
    bool m_renderScheduled = false;
    int m_currentPage = 0;
    float m_zoom = 1.5f;

    // Order matters: the document must be destroyed before the context.
    FzContext m_ctx;
    std::optional<FzDocument> m_doc;
};
