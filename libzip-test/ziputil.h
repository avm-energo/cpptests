#include <QFile>
#include <zip.h>

class ZipUtil
{
private:
    ZipUtil() { };

public:
    ZipUtil(ZipUtil const &) = delete;
    void operator=(ZipUtil const &) = delete;

    static ZipUtil &getInstance();
    static int CompressFile(const QString &filename, const QString &zipFileName);
    static int CompressDir(const QString &dirname, const QString &zipFileName);
    static int DecompressFile(const QString &zipFileName, const QString &dirname);
};
