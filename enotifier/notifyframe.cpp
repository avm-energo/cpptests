#include "notifyframe.h"

NotifyFrame::NotifyFrame(QWidget *parent) : QFrame(parent) { }

void NotifyFrame::addMessage(const QString &msg)
{
    NotifyMessage nmsg(msg);
    m_msgQueue.enqueue(nmsg);
    nmsg.startSliding();
}
