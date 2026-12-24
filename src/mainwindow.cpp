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

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("WarmReader"));
    resize(900, 1000);

    m_pageLabel = new QLabel(QStringLiteral("Откройте PDF…"), this);
    m_pageLabel->setAlignment(Qt::AlignCenter);

    auto* scrollArea = new QScrollArea(this);
    scrollArea->setWidget(m_pageLabel);
    scrollArea->setWidgetResizable(true);
    setCentralWidget(scrollArea);

    auto* openAction = new QAction(QStringLiteral("Открыть"), this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);

    auto* toolbar = addToolBar(QStringLiteral("Основная"));
    toolbar->addAction(openAction);
}

void MainWindow::openFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Открыть PDF"),
        QString(),
        QStringLiteral("PDF (*.pdf);;Все файлы (*)"));

    if (path.isEmpty())
        return;

    try {
        std::optional<FzDocument> doc;
        doc.emplace(m_ctx, path.toStdString());
        const int pages = doc->pageCount();

        m_doc = std::move(doc);

        const QString name = QFileInfo(path).fileName();
        setWindowTitle(QStringLiteral("%1 — WarmReader").arg(name));
        m_pageLabel->setText(QStringLiteral("Файл открыт: %1\nСтраниц: %2").arg(name).arg(pages));
        statusBar()->showMessage(QStringLiteral("Открыт %1, страниц: %2").arg(name).arg(pages));
    } catch (const std::exception& e) {
        QMessageBox::warning(
            this,
            QStringLiteral("Ошибка открытия"),
            QStringLiteral("Не удалось открыть %1:\n%2").arg(path, QString::fromUtf8(e.what())));
    }
}
