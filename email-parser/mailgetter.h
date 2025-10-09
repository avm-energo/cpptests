#pragma once
#include <curl/curl.h>

#include <QObject>

class MailGetter : public QObject
{
    Q_OBJECT
public:
    struct EMail
    {
        QString header;
        QString body;
    };

    explicit MailGetter(
        const QString &mailServer, const QString &username, const QString &password, QObject *parent = nullptr);
    QList<EMail> getMails();
    size_t curlCallback(void *contents, size_t size, size_t nmemb, void *userp);

signals:

private:
    CURL *m_curl;
    QString m_mailServer;
    QString m_userName;
    QString m_password;
};
