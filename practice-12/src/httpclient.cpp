#include "httpclient.h"

#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>

QNetworkRequest HttpClient::makeRequest(const QUrl &url, const QString &token)
{
    QNetworkRequest request(url);
    request.setRawHeader("Accept", "application/json");
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::ManualRedirectPolicy);
    if (!token.isEmpty()) {
        request.setRawHeader("Authorization", "Bearer " + token.toUtf8());
    }
    return request;
}

QString HttpClient::sendGetRequest(const QUrl &url, const QString &token,
                                   QString *error, int *statusCode)
{
    return readResponse(manager.get(makeRequest(url, token)), error, statusCode);
}

QString HttpClient::sendPostRequest(const QUrl &url, const QJsonObject &json, const QString &token,
                                    QString *error, int *statusCode)
{
    QNetworkRequest request = makeRequest(url, token);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    return readResponse(manager.post(request, QJsonDocument(json).toJson(QJsonDocument::Compact)),
                        error, statusCode);
}

QString HttpClient::sendPutRequest(const QUrl &url, const QJsonObject &json, const QString &token,
                                   QString *error, int *statusCode)
{
    QNetworkRequest request = makeRequest(url, token);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    return readResponse(manager.put(request, QJsonDocument(json).toJson(QJsonDocument::Compact)),
                        error, statusCode);
}

QString HttpClient::sendDeleteRequest(const QUrl &url, const QString &token,
                                      QString *error, int *statusCode)
{
    return readResponse(manager.deleteResource(makeRequest(url, token)), error, statusCode);
}

QString HttpClient::readResponse(QNetworkReply *reply, QString *error, int *statusCode)
{
    QEventLoop loop;
    QTimer timeout;
    timeout.setSingleShot(true);
    bool timedOut = false;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QObject::connect(&timeout, &QTimer::timeout, &loop, [&] {
        timedOut = true;
        reply->abort();
        loop.quit();
    });
    if (!reply->isFinished()) {
        timeout.start(10000);
        loop.exec(QEventLoop::ExcludeUserInputEvents);
        timeout.stop();
    }

    const int code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (statusCode) {
        *statusCode = code;
    }
    if (error) {
        error->clear();
        if (timedOut) {
            *error = QObject::tr("Сервер не ответил за 10 секунд.");
        } else if (reply->error() != QNetworkReply::NoError) {
            *error = reply->errorString();
        } else if (code < 200 || code >= 300) {
            *error = QObject::tr("Сервер не подтвердил выполнение запроса.");
        }
    }
    const QString body = QString::fromUtf8(reply->isOpen() ? reply->readAll() : QByteArray{});
    reply->deleteLater();
    return body;
}
