#include "registrationwindow.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

RegistrationWindow::RegistrationWindow(const QUrl &server)
    : collectionUrl(server.toEncoded(QUrl::RemovePath) + "/register/user/"),
      fields{{
          {"login", new QLineEdit},
          {"fio", new QLineEdit},
          {"passport", new QLineEdit},
          {"birthday", new QLineEdit},
          {"phoneNumber", new QLineEdit},
          {"email", new QLineEdit},
      }},
      controls(new QWidget),
      loginEdit(fields.front().edit),
      maleButton(new QRadioButton(tr("Мужской"))),
      femaleButton(new QRadioButton(tr("Женский")))
{
    setWindowTitle(tr("Практическая работа №12 — Регистрация"));
    resize(480, 320);

    const std::array<QString, 6> labels = {
        tr("Логин"), tr("ФИО"), tr("Паспорт"), tr("Дата рождения"), tr("Телефон"), tr("Эл. почта"),
    };
    auto *form = new QFormLayout(controls);
    for (std::size_t index = 0; index < fields.size(); ++index) {
        const Field &field = fields[index];
        field.edit->setObjectName(QString::fromLatin1(field.key));
        form->addRow(labels[index], field.edit);
    }
    fields[3].edit->setPlaceholderText(tr("ГГГГ-ММ-ДД"));

    auto *gender = new QWidget;
    auto *genderLayout = new QHBoxLayout(gender);
    genderLayout->setContentsMargins(0, 0, 0, 0);
    maleButton->setObjectName(QStringLiteral("male"));
    femaleButton->setObjectName(QStringLiteral("female"));
    maleButton->setChecked(true);
    genderLayout->addWidget(maleButton);
    genderLayout->addWidget(femaleButton);
    genderLayout->addStretch();
    form->insertRow(2, tr("Пол"), gender);

    auto *actions = new QHBoxLayout;
    const auto addAction = [this, actions](const QString &label, Action action) {
        auto *button = new QPushButton(label);
        button->setObjectName(label);
        actions->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, action] { send(action); });
    };
    addAction(QStringLiteral("GET"), Action::Get);
    addAction(QStringLiteral("POST"), Action::Post);
    addAction(QStringLiteral("PUT"), Action::Put);
    addAction(QStringLiteral("DELETE"), Action::Delete);
    form->addRow(actions);

    auto *serverLabel = new QLabel(tr("Сервер %1").arg(server.toDisplayString()));
    serverLabel->setTextFormat(Qt::PlainText);
    serverLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(serverLabel);
    layout->addWidget(controls);
    layout->addStretch();
}

static void showMessage(QWidget *parent, QMessageBox::Icon icon, const QString &title,
                        const QString &text)
{
    QMessageBox message(icon, title, {}, QMessageBox::Ok, parent);
    message.setTextFormat(Qt::PlainText);
    message.setText(text);
    message.exec();
}

QJsonObject RegistrationWindow::readForm() const
{
    QJsonObject record;
    for (const Field &field : fields) {
        record.insert(QString::fromLatin1(field.key), field.edit->text().trimmed());
    }
    record.insert(QStringLiteral("gender"), maleButton->isChecked() ? QStringLiteral("male")
                                                                   : QStringLiteral("female"));
    return record;
}

bool RegistrationWindow::fillForm(const QByteArray &body)
{
    const QJsonObject record = QJsonDocument::fromJson(body).object();
    for (const Field &field : fields) {
        if (!record.value(QString::fromLatin1(field.key)).isString()) {
            return false;
        }
    }
    const QString gender = record.value(QStringLiteral("gender")).toString();
    if (gender != QStringLiteral("male") && gender != QStringLiteral("female")) {
        return false;
    }

    for (const Field &field : fields) {
        field.edit->setText(record.value(QString::fromLatin1(field.key)).toString());
    }
    maleButton->setChecked(gender == QStringLiteral("male"));
    femaleButton->setChecked(gender == QStringLiteral("female"));
    return true;
}

void RegistrationWindow::send(Action action)
{
    const QString login = loginEdit->text().trimmed();
    if (login.isEmpty() || login == QStringLiteral(".") || login == QStringLiteral("..")) {
        showMessage(this, QMessageBox::Warning, tr("Регистрация"), tr("Укажите логин."));
        loginEdit->setFocus();
        return;
    }

    controls->setEnabled(false);
    const QUrl collection = QUrl::fromEncoded(collectionUrl);
    const QUrl user = QUrl::fromEncoded(collectionUrl + QUrl::toPercentEncoding(login));
    QString response;
    QString error;
    int statusCode = 0;
    switch (action) {
    case Action::Get:
        response = client.sendGetRequest(user, {}, &error, &statusCode);
        break;
    case Action::Post:
        response = client.sendPostRequest(collection, readForm(), {}, &error, &statusCode);
        break;
    case Action::Put:
        response = client.sendPutRequest(collection, readForm(), {}, &error, &statusCode);
        break;
    case Action::Delete:
        response = client.sendDeleteRequest(user, {}, &error, &statusCode);
        break;
    }
    showResponse(action, statusCode, response, error);
    controls->setEnabled(true);
}

void RegistrationWindow::showResponse(Action action, int statusCode, const QString &body,
                                      const QString &error)
{
    const QByteArray utf8 = body.toUtf8();
    const QJsonDocument document = QJsonDocument::fromJson(utf8);
    const QString http = tr("HTTP %1").arg(statusCode);
    QString text;
    QMessageBox::Icon icon = QMessageBox::Information;
    if (!error.isEmpty()) {
        icon = QMessageBox::Critical;
        text = statusCode > 0
            ? tr("%1. %2").arg(http, error)
            : tr("Ошибка соединения. %1").arg(error);
    } else if (action == Action::Get && !fillForm(utf8)) {
        icon = QMessageBox::Critical;
        text = tr("%1. В ответе нет данных регистрации ожидаемого формата.").arg(http);
    } else {
        text = tr("%1. Запрос выполнен.").arg(http);
    }
    if (!body.isEmpty()) {
        text += QStringLiteral("\n\n");
        text += document.isNull() ? body : QString::fromUtf8(document.toJson(QJsonDocument::Indented));
    }
    showMessage(this, icon, tr("Регистрация"), text);
}
