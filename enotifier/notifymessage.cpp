#include "notifymessage.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>

NotifyMessage::NotifyMessage(const QString &msg, QWidget *parent) : QFrame(parent)
{
    QHBoxLayout *hlyout = new QHBoxLayout;
    QLabel *lbl = new QLabel(msg);
    lbl->setWordWrap(true);
    hlyout->addWidget(lbl);
    setLayout(hlyout);
    hide();
}

void NotifyMessage::startSliding()
{
    QTimer *timer = new QTimer(this);
}
