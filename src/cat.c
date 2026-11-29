#include "shell_progs.h"

#include <string.h>
#include <stdio.h>

#define CAT_BUFF_BYTES 512

static char cat_buff[CAT_BUFF_BYTES + 1];

int cat(PUGFS *fs, PATH *file) {
    if (!fs || !file) return -1;

    struct pugfs_filestat stat;
    int res = pugfs_fstat(fs, file, &stat);
    if (res != 0) {
        return -2;
    }
    
    if (stat.type != PUGFS_FILE_FILE) {
        return -3; // cannot 'cat' a dir
    }

    pugfs_fd fd = pugfs_fopen(fs, file, PUGFS_FILE_MODE_READ);
    if (fd <= 0) {
        return -4;
    }

    size_t remaining = stat.size;
    while (remaining > 0) {
        memset(cat_buff, 0, CAT_BUFF_BYTES + 1);
        size_t bytes_to_read = remaining >= CAT_BUFF_BYTES ? CAT_BUFF_BYTES : remaining;
        res = pugfs_fread(fs, cat_buff, bytes_to_read, 1, fd);
        if ((size_t)res != 1) {
            return -5;
        }
        remaining -= bytes_to_read;
        printf("%s", cat_buff);
    }
    printf("\n");

    return pugfs_fclose(fs, fd);
}