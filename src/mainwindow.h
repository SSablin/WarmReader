#pragma once

#include <QList>
#include <QMainWindow>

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

private slots:
    void openFile();
    void previousPage();
    void nextPage();

private:
    void showMessage(const QString& text);
    void clearPages();
    void renderAllPages();
    void goToPage(int pageIndex);
    void updatePageActions();

    QAction* m_prevPageAction = nullptr;
    QAction* m_nextPageAction = nullptr;
    QScrollArea* m_scrollArea = nullptr;
    QWidget* m_pagesContainer = nullptr;
    QVBoxLayout* m_pagesLayout = nullptr;
    QList<QLabel*> m_pageLabels;
    int m_currentPage = 0;

    // Order matters: the document must be destroyed before the context.
    FzContext m_ctx;
    std::optional<FzDocument> m_doc;
};
