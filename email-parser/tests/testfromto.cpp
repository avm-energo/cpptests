#include "testfromto.h"

#include "../src/mailgetter.h"
#include "../src/mailsender.h"

TestFromToClass::TestFromToClass(QObject *parent) : QObject(parent) { }

void TestFromToClass::initTestCase() { }

void TestFromToClass::init()
{
    translateMap = { { "=?UTF-8?B?0JDRhNCw0L3QsNGB0YzQtdCyINCQLtCULg==?=", "Афанасьев А.Д." },
        { "=?UTF-8?B?0K7RgNC40Lkg0KHRg9GI0L7Qug==?=", "Юрий Сушок" },
        { "=?UTF-8?B?0JLQsNC70YPQudGB0LrQuNGFINCQLiDQni4=?=", "Валуйских А. О." },
        { "=?UTF-8?B?J9Cc0L7RgNGB0L7QsiDQkNC70LXQutGB0LDQvdC00YAn?=", "'Морсов Александр'" },
        { "=?UTF-8?B?UmU6IEZXOiDQn9C40YHRjNC80L4g0LjRgdGFLiA5NzY0NSDQvtGCIDEw?=", "Re: FW: Письмо исх. 97645 от 10" } };
}

void TestFromToClass::cleanup() { }

void TestFromToClass::cleanupTestCase() { }

void TestFromToClass::utf8base64ToNormalTest()
{
    MailGetter *getter = new MailGetter;
    for (auto i = translateMap.cbegin(), end = translateMap.cend(); i != end; ++i)
    {
        QString key = i.key();
        QStringList sl = getter->getNormalFromUtf8Base64String(key);
        QVERIFY(sl.size() > 0);
        QString str = QString("%1 != %2").arg(sl.at(0), i.value());
        QVERIFY2(sl.at(0) == i.value(), str.toStdString().c_str());
    }
    delete getter;
}

void TestFromToClass::normalToUtf8Base64Test()
{
    MailSender *sender = new MailSender;
    for (auto i = translateMap.cbegin(), end = translateMap.cend(); i != end; ++i)
    {
        QString value = i.value();
        QString str = sender->convertToUtf8Base64(value);
        QString strer = QString("%1 != %2").arg(str, i.key());
        QVERIFY2(str == i.key(), strer.toStdString().c_str());
    }
    delete sender;
}

QTEST_GUILESS_MAIN(TestFromToClass)
