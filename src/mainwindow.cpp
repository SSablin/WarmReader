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

    auto* scrollArea = new QScrollArea(this);
    scrollArea->setWidget(m_pagesContainer);
    scrollArea->setWidgetResizable(true);
    setCentralWidget(scrollArea);

    showMessage(tr("Open a PDF…"));

    auto* openAction = new QAction(tr("Open"), this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);

    auto* toolbar = addToolBar(tr("Main"));
    toolbar->addAction(openAction);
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

        const QString name = QFileInfo(path).fileName();
        setWindowTitle(tr("%1 — WarmReader").arg(name));
        renderAllPages();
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
    while (QLayoutItem* item = m_pagesLayout->takeAt(0)) {
        delete item->widget();
        delete item;
    }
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
        } catch (const std::exception& e) {
            showMessage(tr("Could not render page %1:\n%2")
                            .arg(page + 1)
                            .arg(QString::fromUtf8(e.what())));
        }
    }
}
