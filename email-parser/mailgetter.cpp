#include "mailgetter.h"

#include <QtDebug>

MailGetter::MailGetter(const QString &mailServer, const QString &username, const QString &password, QObject *parent)
    : QObject { parent }
    , m_userName(username)
    , m_mailServer(mailServer)
    , m_password(password)
{
    curl_global_init(CURL_GLOBAL_DEFAULT);
    m_curl = curl_easy_init();
}

size_t MailGetter::curlCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((std::string *)userp)->append((char *)contents, size * nmemb);
    return size * nmemb;
}

QList<MailGetter::EMail> MailGetter::getMails()
{
    QList<EMail> emails;
    if (!m_curl)
    {
        qDebug() << "Failed to init curl\n";
        return emails;
    }
    std::string url = "imaps://" + m_mailServer.toStdString() + "/" + m_userName.toStdString();
    curl_easy_setopt(m_curl, CURLOPT_USERNAME, m_userName.toStdString().c_str());
    curl_easy_setopt(m_curl, CURLOPT_PASSWORD, m_password.toStdString().c_str());
    curl_easy_setopt(m_curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(m_curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(m_curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(m_curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(m_curl, CURLOPT_CUSTOMREQUEST, "SEARCH ALL");

    std::string searchResponse;
    curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, &MailGetter::curlCallback);
    curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &searchResponse);

    CURLcode res = curl_easy_perform(m_curl);
    if (res != CURLE_OK)
    {
        qDebug() << "Search failed: " << curl_easy_strerror(res) << "\n";
        return emails;
    }

    // Parse SEARCH response to get message sequence numbers
    std::vector<std::string> msgNums;
    size_t pos = searchResponse.find("* SEARCH");
    if (pos == std::string::npos)
    {
        qDebug() << "No messages found\n";
        return emails;
    }
    pos += 8; // length of "* SEARCH"
    while (pos < searchResponse.size())
    {
        while (pos < searchResponse.size()
            && (searchResponse[pos] == ' ' || searchResponse[pos] == '\r' || searchResponse[pos] == '\n'))
            ++pos;
        if (pos >= searchResponse.size() || !isdigit(searchResponse[pos]))
            break;
        size_t start = pos;
        while (pos < searchResponse.size() && isdigit(searchResponse[pos]))
            ++pos;
        msgNums.push_back(searchResponse.substr(start, pos - start));
    }

    // For each message number, fetch header and body
    for (const auto &msgNum : msgNums)
    {
        EMail email;
        // Fetch header
        std::string headerUrl = url + "/;MAILINDEX=" + msgNum;
        curl_easy_setopt(m_curl, CURLOPT_URL, headerUrl.c_str());
        curl_easy_setopt(m_curl, CURLOPT_CUSTOMREQUEST, ("FETCH " + msgNum + " BODY[HEADER]").c_str());

        std::string headerData;
        curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &headerData);
        res = curl_easy_perform(m_curl);
        if (res != CURLE_OK)
        {
            qDebug() << "Fetch header failed: " << curl_easy_strerror(res) << "\n";
            continue;
        }
        email.header = QString::fromStdString(headerData);

        // Fetch body
        curl_easy_setopt(m_curl, CURLOPT_CUSTOMREQUEST, ("FETCH " + msgNum + " BODY[TEXT]").c_str());
        std::string bodyData;
        curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &bodyData);
        res = curl_easy_perform(m_curl);
        if (res != CURLE_OK)
        {
            qDebug() << "Fetch body failed: " << curl_easy_strerror(res) << "\n";
            continue;
        }
        email.body = QString::fromStdString(bodyData);

        emails.push_back(email);
    }

    return emails;
}
