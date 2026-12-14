#include "registrationwindow.h"

#include <QApplication>
#include <QDebug>
#include <QLineEdit>
#include <QMessageBox>
#include <QProcess>
#include <QPushButton>
#include <QRadioButton>
#include <QTimer>

namespace {

bool expect(bool condition, const char *description)
{
    if (!condition) {
        qCritical().noquote() << description;
    }
    return condition;
}

QString click(RegistrationWindow &window, const QString &name)
{
    QString response;
    QTimer dismiss;
    QObject::connect(&dismiss, &QTimer::timeout, &window, [&] {
        auto *message = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
        if (message && message->parentWidget() == &window) {
            response = message->text();
            message->accept();
        }
    });
    dismiss.start(10);
    window.findChild<QPushButton *>(name)->click();
    return response;
}

bool returns(RegistrationWindow &window, const QString &action, int statusCode)
{
    const QString message = click(window, action);
    if (!message.startsWith(QStringLiteral("HTTP %1.").arg(statusCode))) {
        qCritical().noquote() << action << "expected HTTP" << statusCode << "but got" << message;
        return false;
    }
    return true;
}

bool exerciseRegistration(RegistrationWindow &window)
{
    auto *login = window.findChild<QLineEdit *>(QStringLiteral("login"));
    auto *fio = window.findChild<QLineEdit *>(QStringLiteral("fio"));
    auto *passport = window.findChild<QLineEdit *>(QStringLiteral("passport"));
    auto *birthday = window.findChild<QLineEdit *>(QStringLiteral("birthday"));
    auto *phone = window.findChild<QLineEdit *>(QStringLiteral("phoneNumber"));
    auto *email = window.findChild<QLineEdit *>(QStringLiteral("email"));
    auto *male = window.findChild<QRadioButton *>(QStringLiteral("male"));
    auto *female = window.findChild<QRadioButton *>(QStringLiteral("female"));
    const QString testLogin = QStringLiteral("тест / +?#");
    const QString testFio = QStringLiteral("Петрова Анна Сергеевна");
    const QString testPassport = QStringLiteral("0000 000000");
    const QString testBirthday = QStringLiteral("2000-01-02");
    const QString testPhone = QStringLiteral("+70000000000");
    const QString testEmail = QStringLiteral("test@example.test");
    bool ok = expect(click(window, QStringLiteral("GET")) == QStringLiteral("Укажите логин."),
                     "GET without a login did not show a validation dialog");
    login->setText(testLogin);
    fio->setText(QStringLiteral("Первоначальное ФИО"));
    passport->setText(testPassport);
    birthday->setText(testBirthday);
    phone->setText(testPhone);
    email->setText(testEmail);

    ok &= returns(window, QStringLiteral("GET"), 404);
    ok &= returns(window, QStringLiteral("POST"), 201);
    ok &= returns(window, QStringLiteral("POST"), 409);

    fio->setText(testFio);
    female->setChecked(true);
    ok &= returns(window, QStringLiteral("PUT"), 200);

    fio->clear();
    passport->clear();
    birthday->clear();
    phone->clear();
    email->clear();
    male->setChecked(true);
    ok &= returns(window, QStringLiteral("GET"), 200);
    ok &= expect(login->text() == testLogin && fio->text() == testFio && female->isChecked()
                 && passport->text() == testPassport && birthday->text() == testBirthday
                 && phone->text() == testPhone && email->text() == testEmail,
                 "GET did not restore all registration fields after PUT");

    ok &= returns(window, QStringLiteral("DELETE"), 204);
    fio->setText(QStringLiteral("Текущие данные формы"));
    ok &= returns(window, QStringLiteral("GET"), 404);
    ok &= expect(fio->text() == QStringLiteral("Текущие данные формы"),
                 "Failed GET changed the registration form");
    ok &= returns(window, QStringLiteral("PUT"), 404);
    return ok;
}

} // namespace

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 3) {
        qCritical("Expected a Python interpreter and the demo server script");
        return 2;
    }

    QProcess server;
    server.setProcessChannelMode(QProcess::ForwardedErrorChannel);
    server.start(app.arguments().at(1), {app.arguments().at(2), QStringLiteral("--port"),
                                        QStringLiteral("0")});
    const bool ready = server.waitForStarted(4000)
        && (server.canReadLine() || server.waitForReadyRead(4000)) && server.canReadLine();
    const QUrl serverUrl(QString::fromUtf8(server.readLine().trimmed()));
    bool ok = expect(ready && serverUrl.port() > 0, "Demo server did not start");
    if (ok) {
        RegistrationWindow window(serverUrl);
        window.show();
        ok = exerciseRegistration(window);
    }
    if (server.state() != QProcess::NotRunning) {
        server.kill();
        server.waitForFinished(4000);
    }
    return ok ? 0 : 1;
}
