#pragma once

#include <QNetworkAccessManager>
#include <QString>

class QJsonObject;
class QNetworkRequest;
class QUrl;

class HttpClient
{
public:
    QString sendGetRequest(const QUrl &url, const QString &token = {},
                           QString *error = nullptr, int *statusCode = nullptr);
    QString sendPostRequest(const QUrl &url, const QJsonObject &json, const QString &token = {},
                            QString *error = nullptr, int *statusCode = nullptr);
    QString sendPutRequest(const QUrl &url, const QJsonObject &json, const QString &token = {},
                           QString *error = nullptr, int *statusCode = nullptr);
    QString sendDeleteRequest(const QUrl &url, const QString &token = {},
                              QString *error = nullptr, int *statusCode = nullptr);

private:
    static QNetworkRequest makeRequest(const QUrl &url, const QString &token);
    static QString readResponse(QNetworkReply *reply, QString *error, int *statusCode);

    QNetworkAccessManager manager;
};
