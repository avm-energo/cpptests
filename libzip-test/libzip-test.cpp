#include "ziputil.h"

int main(int argc, char *argv[])
{
    printf("libzip version is %s\n", zip_libzip_version());

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    ZipUtil::getInstance().CompressFile(argv[1], argv[2]);
}
