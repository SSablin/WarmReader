#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QLocale>
#include <QTranslator>

#include "mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("WarmReader"));
    app.setOrganizationName(QStringLiteral("WarmReader"));

    const QLocale locale = QLocale::system();
    const QString translationsDir =
        QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("translations"));
    QTranslator translator;
    const QStringList candidates = {
        QStringLiteral("warmreader_") + locale.name(),
        QStringLiteral("warmreader_") + locale.name().section(QLatin1Char('_'), 0, 0),
    };
    for (const QString& name : candidates) {
        if (translator.load(name, translationsDir)) {
            app.installTranslator(&translator);
            break;
        }
    }

    MainWindow window;
    if (argc > 1)
        window.openPath(QString::fromLocal8Bit(argv[1]));
    window.show();

    return app.exec();
}
