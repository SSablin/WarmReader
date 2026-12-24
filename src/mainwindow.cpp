#include "mainwindow.h"

#include <QAction>
#include <QKeySequence>
#include <QLabel>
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
    // TODO(милстоун 0): QFileDialog → FzDocument → renderPage → QPixmap.
    statusBar()->showMessage(QStringLiteral("Открытие PDF пока не реализовано"));
}
