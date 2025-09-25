#ifndef NOTIFYFRAME_H
#define NOTIFYFRAME_H

#include "notifymessage.h"

#include <QFrame>
#include <QQueue>
#include <QWidget>

class NotifyFrame : public QFrame
{
    Q_OBJECT
public:
    NotifyFrame(QWidget *parent = nullptr);

    void addMessage(const QString &msg);

private:
    QQueue<NotifyMessage> m_msgQueue;
};

#endif // NOTIFYFRAME_H
