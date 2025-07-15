#include "virtualbaseclass.h"

VirtualBaseClass::VirtualBaseClass(QObject *parent) : QObject(parent)
{
    value = 0;
}

void VirtualBaseClass::slotFunc()
{
    slotImpl();
}
