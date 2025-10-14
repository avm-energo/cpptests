#include "mailsender.h"

#include <curl/curl.h>

#include <QDateTime>

char *MailSender::m_message = nullptr;

MailSender::MailSender(QObject *parent) : QObject { parent } { }

void MailSender::setProperties(const QString &mailServer, const QString &username, const QString &password)
{
    m_mailServer = mailServer;
    m_userName = username;
    m_userPsw = password;
}

int MailSender::sendMail(const EMail &mail)
{
    CURL *curl;
    CURLcode res = CURLE_OK;
    struct curl_slist *recipients = nullptr;
    struct UploadStatus uploadStatus = { 0 };

    m_payLoad = QString("Date: %1\r\n"
                        "To: %2\r\n"
                        "Cc: %3\r\n"
                        "From: %4\r\n"
                        "Sender: %5\r\n"
                        "Message-ID: \r\n" // to be filled by smtp mail server
                        "In-Reply-To: %6\r\n"
                        "Subject: %7\r\n"
                        "\r\n"             /* empty line to divide headers from body, see RFC 5322 */
                        "%8")              // body
                    .arg(QDateTime::currentDateTime().toString(Qt::RFC2822Date), mail.to.join(","), mail.cc.join(","),
                        "Регистратор рекламаций <claimtest@asu-vei.ru>", "claimtest@asu-vei.ru", mail.inReplyTo,
                        mail.subject, mail.body);
    m_messageBA = m_payLoad.toLocal8Bit();
    m_message = m_messageBA.data();
    qDebug() << "message to send: " << m_message;

    QStringList tosl = toUtf8Base64(mail.to);
    QStringList ccsl = toUtf8Base64(mail.cc);
    curl = curl_easy_init();
    if (curl)
    {
        /* This is the URL for your mailserver. In this example we connect to the
           smtp-submission port as we require an authenticated connection. */
        std::string url = "smtp://" + m_mailServer.toStdString() + ":25";
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

        /* Set the username and password */
        curl_easy_setopt(curl, CURLOPT_USERNAME, m_userName.toStdString().c_str());
        curl_easy_setopt(curl, CURLOPT_PASSWORD, m_userPsw.toStdString().c_str());

        /* Set the authorization identity (identity to act as) */
        curl_easy_setopt(curl, CURLOPT_SASL_AUTHZID, "ClaimTest");

        /* Force PLAIN authentication */
        curl_easy_setopt(curl, CURLOPT_LOGIN_OPTIONS, "AUTH=LOGIN");

        /* Note that this option is not strictly required, omitting it results in
         * libcurl sending the MAIL FROM command with empty sender data. All
         * autoresponses should have an empty reverse-path, and should be directed
         * to the address in the reverse-path which triggered them. Otherwise,
         * they could cause an endless loop. See RFC 5321 Section 4.5.5 for more
         * details.
         */
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, "claimtest@asu-vei.ru");

        /* Add a recipient, in this particular case it corresponds to the
         * To: addressee in the header. */
        for (auto to : tosl)
            recipients = curl_slist_append(recipients, to.toStdString().c_str());
        for (auto to : ccsl)
            recipients = curl_slist_append(recipients, to.toStdString().c_str());
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        /* We are using a callback function to specify the payload (the headers and
         * body of the message). You could just use the CURLOPT_READDATA option to
         * specify a FILE pointer to read from. */
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, &MailSender::readData);
        curl_easy_setopt(curl, CURLOPT_READDATA, &uploadStatus);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, "1");

        /* Send the message */
        res = curl_easy_perform(curl);

        /* Check for errors */
        if (res != CURLE_OK)
            qDebug() << "curl_easy_perform() failed: " << curl_easy_strerror(res);

        /* Free the list of recipients */
        curl_slist_free_all(recipients);

        /* curl does not send the QUIT command until you call cleanup, so you
         * should be able to reuse this connection for additional messages
         * (setting CURLOPT_MAIL_FROM and CURLOPT_MAIL_RCPT as required, and
         * calling curl_easy_perform() again. It may not be a good idea to keep
         * the connection open for a long time though (more than a few minutes may
         * result in the server timing out the connection), and you do want to
         * clean up in the end.
         */
        curl_easy_cleanup(curl);
    }
    return (int)res;
}

size_t MailSender::readData(char *ptr, size_t size, size_t nmemb, void *userp)
{
    struct UploadStatus *upload_ctx = (struct UploadStatus *)userp;
    const char *data;
    size_t room = size * nmemb;

    if ((size == 0) || (nmemb == 0) || ((size * nmemb) < 1))
    {
        return 0;
    }

    data = &m_message[upload_ctx->bytes_read];

    if (data)
    {
        size_t len = strlen(data);
        if (room < len)
            len = room;
        memcpy(ptr, data, len);
        upload_ctx->bytes_read += len;

        return len;
    }

    return 0;
}

QStringList MailSender::toUtf8Base64(const QStringList &insl) const
{
    QStringList outsl;
    for (auto str : insl)
    {
        QStringList sl = str.split("<");
        if (sl.isEmpty())
            qDebug() << "Wrong email";
        else if (sl.size() == 1) // email only
            outsl << str;
        else
        {
            str = sl.at(1);
            str.prepend(" <");
            str.prepend(convertToUtf8Base64(sl.at(0)));
            str.prepend("<");
            str.append(">");
            outsl << str;
        }
    }
    return outsl;
}

QString MailSender::convertToUtf8Base64(const QString &instr) const
{
    QString outstr = "=?UTF-8?B?";
    QByteArray ba = instr.toUtf8();
    outstr += ba.toBase64();
    outstr += "?=";
    return outstr;
}
