#include "registrationwindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName(QStringLiteral("practice12"));

    QCommandLineParser parser;
    parser.addHelpOption();
    const QCommandLineOption serverOption(QStringLiteral("server"),
        QObject::tr("Базовый адрес сервера регистрации."), QStringLiteral("URL"),
        QStringLiteral("http://127.0.0.1:8080"));
    parser.addOption(serverOption);
    parser.process(app);

    const QUrl server(parser.value(serverOption), QUrl::StrictMode);
    if (!server.isValid() || server.host().isEmpty() || !server.userInfo().isEmpty()
        || (server.scheme() != QStringLiteral("http") && server.scheme() != QStringLiteral("https"))
        || (!server.path().isEmpty() && server.path() != QStringLiteral("/"))
        || server.hasQuery() || server.hasFragment()) {
        QMessageBox::critical(nullptr, QObject::tr("Адрес сервера"),
            QObject::tr("Укажите базовый адрес HTTP или HTTPS, например http://127.0.0.1:8080."));
        return 2;
    }

    RegistrationWindow window(server);
    window.show();
    return app.exec();
}
