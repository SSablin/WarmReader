#pragma once

#include <QMainWindow>

#include <optional>

#include "pdf/fz.h"

class QLabel;
class QVBoxLayout;
class QWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void openFile();

private:
    void showMessage(const QString& text);
    void clearPages();
    void renderAllPages();

    QWidget* m_pagesContainer = nullptr;
    QVBoxLayout* m_pagesLayout = nullptr;

    // Order matters: the document must be destroyed before the context.
    FzContext m_ctx;
    std::optional<FzDocument> m_doc;
};
