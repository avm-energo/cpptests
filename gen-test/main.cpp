#include <gen/files/ziputil.h>

#include <QtDebug>

constexpr auto test1 = "/home/anton/temp/test1";
constexpr auto test2 = "/home/anton/temp/test2";
constexpr auto test3 = "/home/anton/temp/test3";
constexpr auto testzip1 = "/home/anton/temp/test1.zip";
constexpr auto testzip2 = "/home/anton/temp/test2.zip";
constexpr auto testzip3 = "/home/anton/temp/test3.zip";

int main(int argc, char *argv[])
{
    ZipUtil::getInstance().CompressFile(test1, testzip1);
    ZipUtil::getInstance().CompressFile(test2, testzip2);
    ZipUtil::getInstance().CompressDir(test3, testzip3);
}
