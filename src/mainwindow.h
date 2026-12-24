#pragma once

#include <QMainWindow>

#include <optional>

#include "pdf/fz.h"

class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void openFile();

private:
    QLabel* m_pageLabel = nullptr;
    int m_page = 0;

    void renderCurrentPage();

    // Порядок важен: документ должен быть уничтожен раньше контекста.
    FzContext m_ctx;
    std::optional<FzDocument> m_doc;
};
