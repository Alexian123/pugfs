#include "shell_progs.h"

#include <string.h>

int echo(PUGFS *fs, PATH *file, int overwrite, const char *text) {
    if (!fs || !file || !text || overwrite < 0 || overwrite > 1) 
        return -1;

    pugfs_file_mode_t mode = overwrite ? PUGFS_FILE_MODE_WRITE : PUGFS_FILE_MODE_APPEND;
    pugfs_fd fd = pugfs_fopen(fs, file, mode);
    if (fd <= 0) {
        return -2;
    }

    size_t len = strlen(text);
    if (len > 0) {
        int res = pugfs_fwrite(fs, text, len, 1, fd);
        if ((size_t)res != 1) {
            return -3;
        }
    }

    return pugfs_fclose(fs, fd);
}