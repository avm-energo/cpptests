#include <gen/files/ziputil.h>

int main(int argc, char *argv[])
{
    // if (argc != 3)
    // {
    //     fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
    //     return 1;
    // }
    QStringList filelist = { "/home/anton/temp/test/test1", "/home/anton/temp/test/test2",
        "/home/anton/temp/test/alise.log", "/home/anton/temp/test/backup/test1/test1" };
    for (auto filename : filelist)
    {
        QByteArray ba;
        QFile file(filename);
        if (file.open(QIODevice::ReadOnly))
            ba = file.readAll();
        ZipUtil::getInstance().AddFile(filename, "/home/anton/temp/test.zip", ba);
    }
    // ZipUtil::getInstance().CompressFile(argv[1], argv[2]);
}
