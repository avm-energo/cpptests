#ifndef VIRTUALBASECLASS_H
#define VIRTUALBASECLASS_H

#include <QObject>

class VirtualBaseClass : public QObject
{
    Q_OBJECT
protected:
    virtual void slotImpl()
    {
        value++;
    };

public:
    VirtualBaseClass(QObject *parent = nullptr);
    int value;

public slots:
    void slotFunc();

private:
};

#endif // VIRTUALBASECLASS_H
