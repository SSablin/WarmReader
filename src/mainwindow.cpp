#include "mainwindow.h"

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QLabel>
#include <QLayoutItem>
#include <QMessageBox>
#include <QPixmap>
#include <QScrollArea>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>

#include "pdf/renderer.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("WarmReader"));
    resize(900, 1000);

    m_pagesContainer = new QWidget(this);
    m_pagesLayout = new QVBoxLayout(m_pagesContainer);
    m_pagesLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    m_pagesLayout->setSpacing(8);

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidget(m_pagesContainer);
    m_scrollArea->setWidgetResizable(true);
    setCentralWidget(m_scrollArea);

    showMessage(tr("Open a PDF…"));

    auto* openAction = new QAction(tr("Open"), this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);

    m_prevPageAction = new QAction(tr("Previous Page"), this);
    m_prevPageAction->setShortcut(QKeySequence(Qt::Key_PageUp));
    m_prevPageAction->setEnabled(false);
    connect(m_prevPageAction, &QAction::triggered, this, &MainWindow::previousPage);

    m_nextPageAction = new QAction(tr("Next Page"), this);
    m_nextPageAction->setShortcut(QKeySequence(Qt::Key_PageDown));
    m_nextPageAction->setEnabled(false);
    connect(m_nextPageAction, &QAction::triggered, this, &MainWindow::nextPage);

    auto* toolbar = addToolBar(tr("Main"));
    toolbar->addAction(openAction);
    toolbar->addSeparator();
    toolbar->addAction(m_prevPageAction);
    toolbar->addAction(m_nextPageAction);
}

void MainWindow::openFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this,
        tr("Open PDF"),
        QString(),
        tr("PDF files (*.pdf);;All files (*)"));

    if (path.isEmpty())
        return;

    try {
        std::optional<FzDocument> doc;
        doc.emplace(m_ctx, path.toStdString());
        const int pages = doc->pageCount();

        m_doc = std::move(doc);
        m_currentPage = 0;

        const QString name = QFileInfo(path).fileName();
        setWindowTitle(tr("%1 — WarmReader").arg(name));
        renderAllPages();
        goToPage(0);
        statusBar()->showMessage(tr("Opened %1, pages: %2").arg(name).arg(pages));
    } catch (const std::exception& e) {
        QMessageBox::warning(
            this,
            tr("Open Error"),
            tr("Could not open %1:\n%2").arg(path, QString::fromUtf8(e.what())));
    }
}

void MainWindow::showMessage(const QString& text)
{
    auto* label = new QLabel(text, m_pagesContainer);
    label->setAlignment(Qt::AlignCenter);
    m_pagesLayout->addWidget(label);
}

void MainWindow::clearPages()
{
    m_pageLabels.clear();
    while (QLayoutItem* item = m_pagesLayout->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    updatePageActions();
}

void MainWindow::updatePageActions()
{
    const int pageCount = m_doc ? m_doc->pageCount() : 0;
    if (m_prevPageAction)
        m_prevPageAction->setEnabled(pageCount > 0 && m_currentPage > 0);
    if (m_nextPageAction)
        m_nextPageAction->setEnabled(pageCount > 0 && m_currentPage + 1 < pageCount);
}

void MainWindow::previousPage()
{
    goToPage(m_currentPage - 1);
}

void MainWindow::nextPage()
{
    goToPage(m_currentPage + 1);
}

void MainWindow::renderAllPages()
{
    clearPages();

    if (!m_doc) {
        showMessage(tr("Open a PDF…"));
        return;
    }

    const int pageCount = m_doc->pageCount();
    for (int page = 0; page < pageCount; ++page) {
        try {
            const QImage image = renderPage(m_ctx, *m_doc, page, 1.5f);
            auto* label = new QLabel(m_pagesContainer);
            label->setAlignment(Qt::AlignCenter);
            label->setPixmap(QPixmap::fromImage(image));
            m_pagesLayout->addWidget(label);
            m_pageLabels.append(label);
        } catch (const std::exception& e) {
            m_pageLabels.append(nullptr);
            showMessage(tr("Could not render page %1:\n%2")
                            .arg(page + 1)
                            .arg(QString::fromUtf8(e.what())));
        }
    }
}

void MainWindow::goToPage(int pageIndex)
{
    if (!m_doc || pageIndex < 0 || pageIndex >= m_doc->pageCount())
        return;

    m_currentPage = pageIndex;
    updatePageActions();

    QLabel* label = m_pageLabels.value(pageIndex);
    if (!label)
        return;

    m_pagesLayout->activate();
    m_scrollArea->ensureWidgetVisible(label, 0, 0);
}