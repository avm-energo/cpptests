#include "mainwindow.h"

#include "mailgetter.h"
#include <widgets/lblfunc.h>
#include <widgets/lefunc.h>
#include <widgets/pbfunc.h>
#include <widgets/tvfunc.h>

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
}

void MainWindow::setTEWithNewHeaders()
{
    QString address = LEFunc::Data(this, "address");
    QString username = LEFunc::Data(this, "username");
    QString password = LEFunc::Data(this, "password");
    MailGetter *getter = new MailGetter(address, username, password);
    QList<MailGetter::EMail> maillist = getter->listBoxes();
    int count = 0;
    m_model->clear();
    m_model->setHeaderData(0, Qt::Horizontal, "From");
    m_model->setHeaderData(1, Qt::Horizontal, "Cc");
    m_model->setHeaderData(2, Qt::Horizontal, "Subject");
    for (auto mail : maillist)
    {
        QStandardItem *item = new QStandardItem(mail.from.join(" "));
        m_model->setItem(count, 0, item);
        item = new QStandardItem(mail.cc.join(" "));
        m_model->setItem(count, 1, item);
        item = new QStandardItem(mail.subject);
        m_model->setItem(count, 2, item);
        ++count;
    }
    TVFunc::AutoResize(this, "tv");
}
