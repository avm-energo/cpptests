#include "ziputil.h"

#include <QDir>
#include <QFileInfo>
#include <QtDebug>
#include <string>

ZipUtil &ZipUtil::getInstance()
{
    static ZipUtil instance;
    return instance;
}

int ZipUtil::CompressFile(const QString &filename, const QString &zipFileName)
{
    zip_error_t error;
    zip_t *za;
    int err;
    zip_source_t *sourceFile;
    std::string filenamestr = filename.toStdString();
    std::string zipfilenamestr = zipFileName.toStdString();

    QFileInfo fi(QString::fromStdString(filenamestr));
    QString fileDirName = fi.dir().path();
    QString fileFileName = fi.fileName();
    std::string charfileFileName = fileFileName.toStdString();

    if ((za = zip_open(zipfilenamestr.c_str(), ZIP_CREATE, &err)) == nullptr)
    {
        zip_error_t error;
        zip_error_init_with_code(&error, err);
        qDebug() << "Cannot open zip archive " << zipFileName << ", error is: " << zip_error_strerror(&error);
        zip_error_fini(&error);
        return 1;
    }

    /* The data can come from any source. To keep the example simple, it is provided in a static buffer here. */
    if ((sourceFile = zip_source_file(za, filenamestr.c_str(), 0, 0)) == nullptr)
    {
        qDebug() << "Cannot create buffer source: " << zip_strerror(za);
        zip_discard(za);
        return 1;
    }

    if ((zip_file_add(za, charfileFileName.c_str(), sourceFile, ZIP_FL_OVERWRITE)) < 0)
    {
        qDebug() << "Cannot add precompressed file: " << zip_strerror(za);
        zip_source_free(sourceFile);
        zip_discard(za);
        return 1;
    }

    if ((zip_close(za)) < 0)
    {
        qDebug() << "Cannot close archive " << zipFileName << ", error: " << zip_strerror(za);
        zip_discard(za);
        return 1;
    }
    return 0;
}

int ZipUtil::CompressDir(const QString &dirname, const QString &zipFileName)
{
    return 0;
}

int ZipUtil::DecompressFile(const QString &zipFileName, const QString &dirname)
{
    return 0;
}
