#pragma once

#include "httpclient.h"

#include <QUrl>
#include <QWidget>

#include <array>

class QJsonObject;
class QLineEdit;
class QRadioButton;

class RegistrationWindow : public QWidget
{
public:
    explicit RegistrationWindow(const QUrl &server);

private:
    enum class Action { Get, Post, Put, Delete };

    struct Field {
        const char *key;
        QLineEdit *edit;
    };

    QJsonObject readForm() const;
    bool fillForm(const QByteArray &body);
    void send(Action action);
    void showResponse(Action action, int statusCode, const QString &body, const QString &error);

    QByteArray collectionUrl;
    HttpClient client;
    std::array<Field, 6> fields;
    QWidget *controls;
    QLineEdit *loginEdit;
    QRadioButton *maleButton;
    QRadioButton *femaleButton;
};
