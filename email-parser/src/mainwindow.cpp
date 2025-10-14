#include "mainwindow.h"

#include "mailsender.h"
#include <widgets/lblfunc.h>
#include <widgets/lefunc.h>
#include <widgets/pbfunc.h>
#include <widgets/tvfunc.h>

#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    m_model = new QStandardItemModel;
    QWidget *w = new QWidget;
    QVBoxLayout *lyout = new QVBoxLayout;
    lyout->addWidget(LEFunc::NewLBL(this, "Имя сервера", "address", true));
    lyout->addWidget(LEFunc::NewLBL(this, "Имя пользователя", "username", true));
    lyout->addWidget(LEFunc::NewPswLBL(this, "Пароль", "password"));
    lyout->addWidget(TVFunc::New(this, "tv", m_model));
    lyout->addWidget(PBFunc::New(this, "", "Далее", [&]() { this->setTEWithNewHeaders(); }));
    LEFunc::SetData(this, "address", "mail.asu-vei.ru");
    LEFunc::SetData(this, "username", "claimtest@asu-vei.ru");
    w->setLayout(lyout);
    setCentralWidget(w);
    QTableView *tv = this->findChild<QTableView *>("tv");
    if (tv != nullptr)
    {
        tv->horizontalHeader()->show();
        connect(tv, &QTableView::doubleClicked, this, &MainWindow::sendMessage);
    }
    const QList<int> chars = { 1042, 1072, 1083, 1091, 1081, 1089, 1082, 1080, 1093, 32 };
    QString tmps;
    for (const int chr : chars)
        tmps += QChar(chr);
    static char *tmpsc = tmps.toLocal8Bit().data();
    static char *tmpsc2 = tmps.toUtf8().data();
    static char *tmpsc3 = tmps.toLatin1().data();
    qDebug() << tmpsc << "\n" << tmpsc2 << "\n" << tmpsc3;
}

void MainWindow::setTEWithNewHeaders()
{
    QString address = LEFunc::Data(this, "address");
    QString username = LEFunc::Data(this, "username");
    QString password = LEFunc::Data(this, "password");
    MailGetter *getter = new MailGetter;
    getter->setProperties(address, username, password);
    m_mails = getter->listBoxes();
    int count = 0;
    m_model->clear();
    m_model->setHeaderData(0, Qt::Horizontal, "Message-ID");
    m_model->setHeaderData(1, Qt::Horizontal, "From");
    m_model->setHeaderData(2, Qt::Horizontal, "Cc");
    m_model->setHeaderData(3, Qt::Horizontal, "Subject");
    for (auto mail : m_mails)
    {
        QStandardItem *item = new QStandardItem(mail.messageId);
        m_model->setItem(count, 0, item);
        item = new QStandardItem(mail.from.join(" "));
        m_model->setItem(count, 1, item);
        item = new QStandardItem(mail.cc.join(" "));
        m_model->setItem(count, 2, item);
        item = new QStandardItem(mail.subject);
        m_model->setItem(count, 3, item);
        ++count;
    }
    TVFunc::AutoResize(this, "tv");
}

void MainWindow::sendMessage(const QModelIndex &index)
{
    MailSender::EMail mail;
    QTableView *tv = this->findChild<QTableView *>("tv");
    if (tv != nullptr)
    {
        QString messageId = tv->model()->index(index.row(), 0).data(Qt::DisplayRole).toString();
        if (!messageId.isEmpty())
        {
            QString address = LEFunc::Data(this, "address");
            QString username = LEFunc::Data(this, "username");
            QString password = LEFunc::Data(this, "password");
            MailGetter *getter = new MailGetter;
            getter->setProperties(address, username, password);
            mail.body = getter->getMsgBody(m_mails[messageId].id);
            MailSender *sender = new MailSender;
            sender->setProperties(address, "claimtest@asu-vei.ru", "b5OGM76k3z");
            mail.from = "Регистратор рекламаций <claimtest@asu-vei.ru>";
            mail.inReplyTo = messageId;
            mail.to = m_mails[messageId].from;
            mail.cc = m_mails[messageId].cc;
            mail.subject = m_mails[messageId].subject.prepend("[00000004] ");
            qDebug() << sender->sendMail(mail);
        }
    }
}
