#include "mainwindow.h"
#include "valueclass.h"

#include <QApplication>
#include <QDateTime>
#include <QHostAddress>
#include <QProcess>
#include <QRegularExpression>
#include <QVariant>
#include <QtDebug>
#include <cstdint>
#include <iostream>
#include <variant>

void resize(QList<float> &list, int size)
{
    int diff = size - list.size();
    float t = 0;
    if (diff > 0)
    {
        list.reserve(diff);
        while (diff--)
            list.append(t);
    }
    else if (diff < 0)
        list.erase(list.end() + diff, list.end());
}

quint32 ping(quint32 addr)
{
    QString exec = "ping";
#ifdef Q_OS_WINDOWS
    QString param = "-n";
#endif
#ifdef Q_OS_LINUX
    QString param = "-c";
#endif
    QHostAddress host(addr);
    auto pingProcess = new QProcess;
    QStringList params { param, "1", host.toString() };

    pingProcess->start(exec, params, QIODevice::ReadOnly);
    if (pingProcess->waitForFinished(100))
    {
        QString p_stdout = pingProcess->readAllStandardOutput();
        QString p_stderr = pingProcess->readAllStandardError();
        QStringList list = p_stderr.isEmpty() ? p_stdout.split("\r\n") : p_stderr.split("\r\n");
        if (std::any_of(list.constBegin(), list.constEnd(),
                [](const QString &i) { return i.contains("TTL", Qt::CaseInsensitive); }))
        {
            delete pingProcess;
            return addr;
        }
    }
    pingProcess->kill();
    pingProcess->waitForFinished();
    delete pingProcess;
    return 0;
}

int main(int argc, char *argv[])
{
    QApplication *a = new QApplication(argc, argv);

    /*    // Set timezone, get timezone

        QProcess *process = new QProcess();
        QString program = "/usr/bin/date";
        QStringList sl = { "+%z" };
        process->start(program, sl);
        if (process->waitForFinished())
        {
            QString tmps = process->readAll();
            QRegularExpression re("\\D\\d\\d");
            QRegularExpressionMatch match = re.match(tmps);
            if (match.hasMatch())
            {
                tmps = match.captured(0);
                int tz = tmps.toInt();
                qDebug() << tmps << " " << tz;
            }
        } */

    // get timezone

    QDateTime datetime = QDateTime::currentDateTime();
    datetime.setTimeSpec(Qt::LocalTime);
    qDebug() << "Current timezone is: " << datetime.offsetFromUtc();

    // exit(0);

    // old tests

    ValueClass vclass;

    QHostAddress address("192.168.1.1");
    uint32_t ip = address.toIPv4Address();
    qDebug() << "IP address: " << address.toString() << " in integer format: " << ip;

    quint32 uintAddress = ping(address.toIPv4Address());
    qDebug() << uintAddress;

    QString str = QString::number(0xFFFFFFFF, 16);
    std::uint32_t sint = str.toUInt();
    qDebug() << sint;
    int count = 0;
    for (int i : { 0, 3 })
    {
        count += i;
    }

    qDebug() << count;

    /*    quint32 dword = 70000;
        QVariant var = dword;
        quint16 word = var.value<quint16>();
        std::cout << word;

        std::variant<quint16, quint32> var2;
        var2 = dword;
        quint16 word2 = std::get<quint16>(var2);
        qDebug() << word2;

        qint8 byte1 = 0xFF;
        qint8 byte0 = 0xAA;
        qint32 I32 = byte0 | (byte1 << 8);
        qDebug() << I32;

        QByteArray ResponseBuffer = QByteArrayLiteral("\xab\xcd\x1f\x72");
        int ival = (((static_cast<quint8>(ResponseBuffer.data()[2]) << 24) & 0xFF000000)
            + ((static_cast<quint8>(ResponseBuffer.data()[3]) << 16) & 0x00FF0000)
            + ((static_cast<quint8>(ResponseBuffer.data()[0]) << 8) & 0x0000FF00)
            + (static_cast<quint8>(ResponseBuffer.data()[1]) & 0x000000FF));
        qDebug() << ival;

        ival = ((ResponseBuffer.data()[2] << 24) & 0xFF000000) + ((ResponseBuffer.data()[3] << 16) & 0x00FF0000)
            + ((ResponseBuffer.data()[0] << 8) & 0x0000FF00) + ((ResponseBuffer.data()[1] & 0x000000FF));
        qDebug() << ival;

        float v = 1.77f;
        vclass.setDataPtr(&v);
        vclass.setFormat(1);
        QVariant valuev;
        valuev.setValue(vclass);
        QVariant values;
        values = valuev;
        ValueClass sclass = qvariant_cast<ValueClass>(values);
        void *ptr = sclass.dataPtr();
        float *sptr = static_cast<float *>(ptr);
        float s = *sptr;

        QList<float> flist;
        resize(flist, 10);
        flist.insert(5, s);
        flist.insert(7, s);
        qDebug() << flist;

        QVector<float> fvector;
        fvector.resize(10);
        fvector.replace(5, v);
        fvector.insert(7, v);
        qDebug() << fvector;

        QString checkBase("check-%1 00");
        foreach (QString str, QStringList({ "a2", "88", "3", "9999" }))
        {
            qDebug() << checkBase.arg(str, 0, 16);
        }
    */
    MainWindow *w = new MainWindow;
    w->show();

    return a->exec();
}
