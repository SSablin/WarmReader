#include <QApplication>

#include "mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("WarmReader"));
    app.setOrganizationName(QStringLiteral("WarmReader"));

    MainWindow window;
    window.show();

    return app.exec();
}
