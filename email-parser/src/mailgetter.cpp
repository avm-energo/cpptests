#include "mailgetter.h"

#include <QChar>
#include <QRegularExpression>
#include <QtDebug>

MailGetter::MailGetter(QObject *parent) : QObject { parent }
{
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

MailGetter::~MailGetter()
{
    curl_global_cleanup();
}

void MailGetter::setProperties(const QString &mailServer, const QString &username, const QString &password)
{
    m_userName = username;
    m_mailServer = mailServer;
    m_password = password;
}

size_t MailGetter::curlCallback(char *contents, size_t size, size_t nmemb, void *userdata)
{
    size_t realsize = nmemb;
    struct Memory *mem = (struct Memory *)userdata;

    char *ptr = reinterpret_cast<char *>(realloc(mem->response, mem->size + realsize + 1));
    if (!ptr)
        return 0; /* out of memory */

    mem->response = ptr;
    memcpy(&(mem->response[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->response[mem->size] = 0;

    return realsize;
}

QByteArray MailGetter::getMsgBody(const QString &msgNum)
{
    QByteArray ba = getResponseFromPop3(RETR, { msgNum }); // get the first string (header)
    QString tmps = ba;
    QStringList sl = tmps.split("\r\n\r\n");
    if (sl.size() > 0)
        sl.removeFirst();
    tmps = sl.join("\r\n\r\n");
    ba = tmps.toUtf8();
    qDebug() << msgNum << " msg header: " << ba;
    return ba;
}

int MailGetter::getMsgCountInInbox(QStringList &messageIds)
{
    QByteArray ba = getResponseFromPop3(LIST); // MsgCount
    QString resp = ba;
    QStringList sl = resp.split("\r\n");
    sl.removeAll("");
    for (const QString &str : sl)
    {
        QRegularExpression regexp("\\d+");
        QRegularExpressionMatch match = regexp.match(str);
        if (match.hasMatch())
            messageIds.append(match.captured(0));
    }
    return sl.size();
}

const QString MailGetter::getMsgHeader(const QString &msgNum)
{
    QByteArray ba = getResponseFromPop3(TOP, { msgNum, "1" }); // get the first string (header)
    qDebug() << msgNum << " msg header: " << ba;
    return ba;
}

QByteArray MailGetter::getResponseFromPop3(Pop3Commands command, QStringList arg)
{
    const QMap<Pop3Commands, QString> commMap
        = { { LIST, "LIST" }, { DELE, "DELE" }, { RETR, "RETR" }, { STAT, "STAT" }, { QUIT, "QUIT" }, { NOOP, "NOOP" },
              { RSET, "RSET" }, { TOP, "TOP" }, { USER, "USER" }, { PASS, "PASS" }, { APOP, "APOP" } };
    CURL *curl;
    CURLcode res = CURLE_OK;
    QByteArray ba;

    m_curl = curl_easy_init();
    m_chunk = { 0 };
    curl = curl_easy_init();
    if (curl)
    {
        /* Set username and password */
        curl_easy_setopt(curl, CURLOPT_USERNAME, m_userName.toStdString().c_str());
        curl_easy_setopt(curl, CURLOPT_PASSWORD, m_password.toStdString().c_str());

        std::string url = "pop3://" + m_mailServer.toStdString();
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_VERBOSE, "1");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &MailGetter::curlCallback);
        /* we pass our 'chunk' struct to the callback function */
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&m_chunk);
        /* Force PLAIN authentication */
        curl_easy_setopt(curl, CURLOPT_LOGIN_OPTIONS, "AUTH=PLAIN");
        /* Set the command */
        QString pop3Command = commMap[command];
        while (!arg.isEmpty())
            pop3Command += " " + arg.takeFirst();
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, pop3Command.toStdString().c_str());

        /* Perform the list */
        res = curl_easy_perform(curl);

        /* Check for errors */
        if (res != CURLE_OK)
            qDebug() << "curl_easy_perform() failed: " << curl_easy_strerror(res);

        ba = QByteArray(m_chunk.response, m_chunk.size);
        qDebug() << ba;
        free(m_chunk.response);
        /* Always cleanup */
        curl_easy_cleanup(curl);
    }
    return ba;
}

QString MailGetter::getFormattedMatchFromString(const QString &regexp, const QString &string)
{
    QString out;
    QRegularExpression re = QRegularExpression(regexp + "(\n|.)*"); // all from regexp to the end
    QRegularExpressionMatch match = re.match(string);
    if (match.hasMatch())
    {
        QString str = match.captured(0);
        QStringList sl = match.captured(0).split("\r\n");
        if (sl.size() > 0)
        {
            QString tmps = sl.takeFirst();
            tmps.remove(regexp);
            out += tmps;
            tmps.clear();
            while (!sl.isEmpty())
            {
                tmps = sl.takeFirst();
                if (!(tmps.startsWith(QChar::Space) || tmps.startsWith("\t")))
                    return out;
                out += tmps;
            }
        }
    }
    return out;
}

QStringList MailGetter::getNormalFromUtf8Base64String(QString &stringToParse)
{
    QStringList outsl;
    int firstUtf8Position = stringToParse.indexOf("=?UTF-8?");
    while (firstUtf8Position != -1)
    {
        int lastUtf8Position = stringToParse.indexOf("?=");
        if (lastUtf8Position != -1)
        {
            firstUtf8Position += 8; // remove prefix
            QString tmps = stringToParse.mid(firstUtf8Position, lastUtf8Position - firstUtf8Position);
            if (tmps.startsWith("B?"))
            {
                tmps.remove(0, 2); // remove Base64 identifier
                QByteArray ba = tmps.toUtf8();
                tmps = QString::fromUtf8(QByteArray::fromBase64Encoding(ba).decoded);
            }
            stringToParse.remove(0, lastUtf8Position + 2);            // without lastutf8 itself
            int firstaddressPosition = stringToParse.indexOf("<");    // first letter of address
            if (firstaddressPosition != -1)
            {
                int lastAddressPosition = stringToParse.indexOf(">"); // last letter of address
                if (lastAddressPosition != -1)
                {
                    tmps += " "
                        + stringToParse.mid(firstaddressPosition, (lastAddressPosition - firstaddressPosition + 1));
                    stringToParse.remove(0, lastAddressPosition + 1);
                }
            }
            outsl.append(tmps);
            firstUtf8Position = stringToParse.indexOf("=?UTF-8?");
        }
    }
    if (!stringToParse.isEmpty())
    {
        stringToParse = stringToParse.simplified();
        outsl.append(stringToParse);
    }
    return outsl;
}

QMap<QString, MailGetter::EMail> MailGetter::listBoxes()
{
    QMap<QString, MailGetter::EMail> list;

    QStringList ids;
    QString from, cc;
    int msgCount = getMsgCountInInbox(ids);
    qDebug() << "Message count: " << msgCount;
    for (const QString &id : ids)
    {
        MailGetter::EMail mail;
        QString header = getMsgHeader(id);
        QRegularExpression regexp("Received:.*[172.16.31.\\d+]");
        QRegularExpressionMatch match = regexp.match(header);
        if (match.hasMatch()) // it's not a spam
        {
            from = getFormattedMatchFromString("From: ", header);
            cc = getFormattedMatchFromString("Cc: ", header);
            mail.subject = getFormattedMatchFromString("Subject: ", header);
            mail.messageId = getFormattedMatchFromString("Message-Id: ", header);
            // parse from and cc to prevent utf-8 base-64 coding
            mail.from = getNormalFromUtf8Base64String(from);
            mail.cc = getNormalFromUtf8Base64String(cc);
            mail.id = id;
            list[mail.messageId] = mail;
        }
    }
    return list;
}
