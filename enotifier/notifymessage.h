#ifndef NOTIFYMESSAGE_H
#define NOTIFYMESSAGE_H

#include <QFrame>
#include <QWidget>

class NotifyMessage : public QFrame
{
    Q_OBJECT
public:
    NotifyMessage(const QString &msg, QWidget *parent = nullptr);

    void startSliding();

signals:
    void newHeight(int height);
};

#endif // NOTIFYMESSAGE_H
