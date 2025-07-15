#ifndef DERIVEDCLASS_H
#define DERIVEDCLASS_H

#include "virtualbaseclass.h"

#include <QObject>

class DerivedClass : public VirtualBaseClass
{
public:
    DerivedClass();

protected:
    virtual void slotImpl() override
    {
        value++;
    };
};

#endif // DERIVEDCLASS_H
