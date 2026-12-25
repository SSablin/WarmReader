#include "mainwindow.h"

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QLabel>
#include <QLayoutItem>
#include <QMessageBox>
#include <QPixmap>
#include <QResizeEvent>
#include <QScrollArea>
#include <QScrollBar>
#include <QStatusBar>
#include <QTimer>
#include <QToolBar>
#include <QVBoxLayout>

#include <algorithm>

#include "pdf/renderer.h"

namespace {
constexpr float kDefaultZoom = 1.5f;
constexpr float kMinZoom = 0.25f;
constexpr float kMaxZoom = 8.0f;
constexpr float kZoomStep = 1.25f;
}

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

    connect(m_scrollArea->verticalScrollBar(), &QScrollBar::valueChanged,
            this, &MainWindow::scheduleRenderVisiblePages);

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

    m_zoomPageUpAction = new QAction(tr("Zoom In"), this);
    m_zoomPageUpAction->setShortcut(QKeySequence::ZoomIn);
    m_zoomPageUpAction->setEnabled(false);
    connect(m_zoomPageUpAction, &QAction::triggered, this, &MainWindow::zoomPageUp);

    m_zoomResetAction = new QAction(tr("Reset Zoom"), this);
    m_zoomResetAction->setShortcut(QKeySequence(Qt::CTRL, Qt::Key_0));
    m_zoomResetAction->setEnabled(false);
    connect(m_zoomResetAction, &QAction::triggered, this, [this] { zoomPage(kDefaultZoom); });

    m_zoomPageDownAction = new QAction(tr("Zoom Out"), this);
    m_zoomPageDownAction->setShortcut(QKeySequence::ZoomOut);
    m_zoomPageDownAction->setEnabled(false);
    connect(m_zoomPageDownAction, &QAction::triggered, this, &MainWindow::zoomPageDown);

    auto* toolbar = addToolBar(tr("Main"));
    toolbar->addAction(openAction);
    toolbar->addSeparator();
    toolbar->addAction(m_prevPageAction);
    toolbar->addAction(m_nextPageAction);
    toolbar->addSeparator();
    toolbar->addAction(m_zoomPageUpAction);
    toolbar->addAction(m_zoomPageDownAction);
    toolbar->addAction(m_zoomResetAction);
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

    openPath(path);
}

void MainWindow::openPath(const QString& path)
{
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
        resetPages();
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
    m_renderedPages.clear();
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
    if (m_zoomPageUpAction)
        m_zoomPageUpAction->setEnabled(pageCount > 0 && m_zoom < kMaxZoom);
    if (m_zoomPageDownAction)
        m_zoomPageDownAction->setEnabled(pageCount > 0 && m_zoom > kMinZoom);
    if (m_zoomResetAction)
        m_zoomResetAction->setEnabled(pageCount > 0 && m_zoom != kDefaultZoom);
}

void MainWindow::previousPage()
{
    goToPage(m_currentPage - 1);
}

void MainWindow::nextPage()
{
    goToPage(m_currentPage + 1);
}

void MainWindow::resetPages()
{
    clearPages();

    if (!m_doc) {
        showMessage(tr("Open a PDF…"));
        return;
    }

    const int pageCount = m_doc->pageCount();
    for (int page = 0; page < pageCount; ++page) {
        try {
            const QSize size = pageSize(m_ctx, *m_doc, page, m_zoom);
            auto* label = new QLabel(m_pagesContainer);
            label->setAlignment(Qt::AlignCenter);
            label->setFixedSize(size);
            label->setProperty("pageIndex", page);
            m_pagesLayout->addWidget(label);
            m_pageLabels.append(label);
        } catch (const std::exception& e) {
            m_pageLabels.append(nullptr);
            showMessage(tr("Could not render page %1:\n%2")
                            .arg(page + 1)
                            .arg(QString::fromUtf8(e.what())));
        }
    }

    scheduleRenderVisiblePages();
}

void MainWindow::scheduleRenderVisiblePages()
{
    if (m_renderScheduled)
        return;

    m_renderScheduled = true;
    QTimer::singleShot(0, this, [this] {
        m_renderScheduled = false;
        renderVisiblePages();
    });
}

void MainWindow::renderVisiblePages()
{
    if (!m_doc)
        return;

    for (int page = 0; page < m_pageLabels.size(); ++page) {
        QLabel* label = m_pageLabels.at(page);
        if (!label || m_renderedPages.contains(page))
            continue;
        if (isPageVisible(label))
            renderPageAt(page);
    }
}

void MainWindow::renderPageAt(int pageIndex)
{
    if (!m_doc || pageIndex < 0 || pageIndex >= m_pageLabels.size())
        return;

    QLabel* label = m_pageLabels.at(pageIndex);
    if (!label || m_renderedPages.contains(pageIndex))
        return;

    m_renderedPages.insert(pageIndex);

    try {
        const QImage image = renderPage(m_ctx, *m_doc, pageIndex, m_zoom);
        label->setPixmap(QPixmap::fromImage(image));
    } catch (const std::exception& e) {
        m_renderedPages.remove(pageIndex);
        label->setText(tr("Could not render page %1:\n%2")
                           .arg(pageIndex + 1)
                           .arg(QString::fromUtf8(e.what())));
    }
}

bool MainWindow::isPageVisible(QLabel* label) const
{
    const QRect viewportRect = m_scrollArea->viewport()->rect();
    const QRect labelRect(label->mapTo(m_scrollArea->viewport(), QPoint(0, 0)), label->size());
    return viewportRect.intersects(labelRect);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    scheduleRenderVisiblePages();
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
    scheduleRenderVisiblePages();
}

void MainWindow::zoomPage(float zoom)
{
    if (!m_doc)
        return;

    zoom = std::clamp(zoom, kMinZoom, kMaxZoom);
    if (zoom == m_zoom)
        return;

    m_zoom = zoom;
    resetPages();
    goToPage(m_currentPage);
    statusBar()->showMessage(tr("Zoom: %1%").arg(qRound(m_zoom * 100)));
}

void MainWindow::zoomPageUp()
{
    zoomPage(m_zoom * kZoomStep);
}

void MainWindow::zoomPageDown()
{
    zoomPage(m_zoom / kZoomStep);
}