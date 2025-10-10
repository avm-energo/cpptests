#pragma once
#include <curl/curl.h>

#include <QObject>

class MailGetter : public QObject
{
    Q_OBJECT
public:
    enum Pop3Commands
    {
        LIST,
        DELE,
        RETR,
        QUIT,
        STAT,
        NOOP,
        RSET,
        TOP,
        USER,
        PASS,
        APOP
    };

    struct EMail
    {
        QStringList from;
        QStringList cc;
        QString subject;
        QString body;
    };
    struct Memory
    {
        char *response;
        size_t size;
    };

    explicit MailGetter(
        const QString &mailServer, const QString &username, const QString &password, QObject *parent = nullptr);
    ~MailGetter();
    QList<EMail> listBoxes();
    static size_t curlCallback(char *contents, size_t size, size_t nmemb, void *userdata);

signals:

private:
    CURL *m_curl;
    QString m_mailServer;
    QString m_userName;
    QString m_password;
    struct Memory m_chunk;

    int getMsgCountInInbox(QStringList &messageIds);
    const QString getMsgHeader(int msgNum);
    QByteArray getResponseFromPop3(Pop3Commands command, QStringList arg = QStringList());
    QString getFormattedMatchFromString(const QString &regexp, const QString &string);
    QStringList getNormalFromUtf8Base64String(QString &stringToParse);
};
