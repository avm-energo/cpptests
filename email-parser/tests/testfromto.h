#pragma once

#include <QObject>
#include <QtTest>

class TestFromToClass : public QObject
{
    Q_OBJECT
public:
    explicit TestFromToClass(QObject *parent = nullptr);

private slots:
    // вызывается перед первой тестовой функцией
    void initTestCase();

    // вызывается перед каждой тестовой функцией
    void init();

    // вызывается после каждой тестовой функции
    void cleanup();

    // вызывается после последней тестовой функции
    void cleanupTestCase();

    void utf8base64ToNormalTest();
    void normalToUtf8Base64Test();

private:
    QMap<QString, QString> translateMap;
};
