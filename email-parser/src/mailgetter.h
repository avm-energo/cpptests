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
        QString id;
        QString messageId;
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

    explicit MailGetter(QObject *parent = nullptr);
    ~MailGetter();
    void setProperties(const QString &mailServer, const QString &username, const QString &password);
    QMap<QString, MailGetter::EMail> listBoxes();
    static size_t curlCallback(char *contents, size_t size, size_t nmemb, void *userdata);
    QByteArray getMsgBody(const QString &msgNum);
    QStringList getNormalFromUtf8Base64String(QString &stringToParse);

signals:

private:
    CURL *m_curl;
    QString m_mailServer;
    QString m_userName;
    QString m_password;
    struct Memory m_chunk;

    int getMsgCountInInbox(QStringList &messageIds);
    const QString getMsgHeader(const QString &msgNum);
    QByteArray getResponseFromPop3(Pop3Commands command, QStringList arg = QStringList());
    QString getFormattedMatchFromString(const QString &regexp, const QString &string);
};
