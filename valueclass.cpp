#include "valueclass.h"

void ValueClass::setDataPtr(void *ptr) { this->dataptr = ptr; }

void *ValueClass::dataPtr() { return this->dataptr; }

void ValueClass::setFormat(int format) { this->format = format; }
