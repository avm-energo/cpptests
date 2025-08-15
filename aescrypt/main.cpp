#include <QCryptographicHash>
#include <QtDebug>
#include <gen/encryption.h>
#include <qaesencryption.h>

int main(int argc, char *argv[])
{
    QAESEncryption encryption(QAESEncryption::AES_256, QAESEncryption::CBC);
    QString src = "123456asdfgh";
    qDebug() << "src: " << src;
    QString key = "123321";
    QString iv("alsdhjflkasdh");
    QByteArray hashKey = QCryptographicHash::hash(key.toLocal8Bit(), QCryptographicHash::Sha256);
    QByteArray hashIV = QCryptographicHash::hash(iv.toLocal8Bit(), QCryptographicHash::Md5);
    QByteArray dest = encryption.encode(src.toLocal8Bit(), hashKey, hashIV);
    qDebug() << "dest: " << dest.toHex();
    dest = encryption.decode(dest, hashKey, hashIV);
    src = QString(encryption.removePadding(dest));
    qDebug() << "new src: " << src;

    src = "123456asdfgh";
    qDebug() << "src: " << src;
    QString deststr = Encryption::getInstance().encrypt(src);
    qDebug() << "deststr: " << deststr;
    src = Encryption::getInstance().decrypt(deststr);
    qDebug() << "new src: " << src;
}
