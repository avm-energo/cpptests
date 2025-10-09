#include "mainwindow.h"

#include "mailgetter.h"
#include <widgets/lblfunc.h>
#include <widgets/lefunc.h>
#include <widgets/pbfunc.h>
#include <widgets/tefunc.h>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    QWidget *w = new QWidget;
    QVBoxLayout *lyout = new QVBoxLayout;
    lyout->addWidget(LEFunc::NewLBL(this, "Имя сервера", "address", true));
    lyout->addWidget(LEFunc::NewLBL(this, "Имя пользователя", "username", true));
    lyout->addWidget(LEFunc::NewPswLBL(this, "Пароль", "password"));
    lyout->addWidget(TEFunc::New(this, "te"));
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
    QList<MailGetter::EMail> maillist = getter->getMails();
    for (auto mail : maillist)
    {
        TEFunc::AppendData(this, "te", mail.header);
        TEFunc::AppendData(this, "te", "\n");
    }
}
