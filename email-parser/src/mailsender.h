#pragma once
#include <QObject>

class MailSender : public QObject
{
    Q_OBJECT
public:
    struct EMail
    {
        QString from;
        QStringList to;
        QStringList cc;
        QString inReplyTo;
        QString subject;
        QString body;
    };
    struct UploadStatus
    {
        size_t bytes_read;
    };

    explicit MailSender(QObject *parent = nullptr);
    void setProperties(const QString &mailServer, const QString &username, const QString &password);

    int sendMail(const EMail &mail);
    QString convertToUtf8Base64(const QString &instr) const;

signals:

private:
    QString m_payLoad;
    static char *m_message;
    QByteArray m_messageBA;
    QString m_mailServer, m_userName, m_userPsw;

    static size_t readData(char *ptr, size_t size, size_t nmemb, void *userp);
    QStringList toUtf8Base64(const QStringList &sl) const;
};
