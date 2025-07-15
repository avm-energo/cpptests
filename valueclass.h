#ifndef VALUECLASS_H
#define VALUECLASS_H

#include <QObject>

class ValueClass
{
public:
    ValueClass() = default;
    ~ValueClass() = default;
    ValueClass(const ValueClass &) = default;
    ValueClass &operator=(const ValueClass &) = default;
    void setDataPtr(void *ptr);
    void *dataPtr();
    void setFormat(int format);

signals:

private:
    void *dataptr;
    QString name;
    QString tooltip;
    int style;
    int format;
    QObject *adddata; // for ComboBoxes - QStringList *, for SpinBoxes - SpbDataStyleAdditionalDataClass *
};

Q_DECLARE_METATYPE(ValueClass);

#endif // VALUECLASS_H
