#include "mainwindow.h"

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QLabel>
#include <QMessageBox>
#include <QScrollArea>
#include <QStatusBar>
#include <QToolBar>
#include <QPixmap>

#include "pdf/renderer.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("WarmReader"));
    resize(900, 1000);

    m_pageLabel = new QLabel(QStringLiteral("Откройте PDF…"), this);
    m_pageLabel->setAlignment(Qt::AlignCenter);

    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidget(m_pageLabel);
    scrollArea->setWidgetResizable(true);
    setCentralWidget(scrollArea);

    auto *openAction = new QAction(QStringLiteral("Открыть"), this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);

    auto *toolbar = addToolBar(QStringLiteral("Основная"));
    toolbar->addAction(openAction);
}

void MainWindow::openFile()
{
    const QString path = QFileDialog::getOpenFileName(this, QStringLiteral("Открыть PDF"), QString(),
                                                      QStringLiteral("PDF (*.pdf);;Все файлы (*)"));

    if (path.isEmpty())
        return;

    try
    {
        std::optional<FzDocument> doc;
        doc.emplace(m_ctx, path.toStdString());
        const int pages = doc->pageCount();

        m_doc = std::move(doc);

        const QString name = QFileInfo(path).fileName();
        setWindowTitle(QStringLiteral("%1 — WarmReader").arg(name));
        m_page = 0;
        renderCurrentPage();
        statusBar()->showMessage(QStringLiteral("Opened %1, pages: %2, path: %3").arg(name).arg(pages).arg(path));
        renderCurrentPage();
    }
    catch (const std::exception &e)
    {
        QMessageBox::warning(this, QStringLiteral("Ошибка открытия"),
                             QStringLiteral("Не удалось открыть %1:\n%2").arg(path, QString::fromUtf8(e.what())));
    }
}

void MainWindow::renderCurrentPage()
{
    if (!m_doc)
        return;

    try
    {
        const QImage image = renderPage(m_ctx, *m_doc, m_page, 1.5f);
        m_pageLabel->setPixmap(QPixmap::fromImage(image));

    }
    catch (const std::exception &e)
    {
        QMessageBox::warning(this, QStringLiteral("Ошибка рендеринга"),
                             QStringLiteral("Не удалось отрендерить страницу %1:\n%2").arg(m_page).arg(QString::fromUtf8(e.what())));
    }
}
