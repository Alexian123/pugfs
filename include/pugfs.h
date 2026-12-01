#ifndef __PUGFS_H
#define __PUGFS_H

#include "disk_img.h"
#include "path.h"

#include <stdlib.h>

#define PUGFS_FILENAME_BYTES 32     // must be padded with '\0'

typedef enum
{
    PUGFS_FILE_MODE_READ,
    PUGFS_FILE_MODE_WRITE,
    PUGFS_FILE_MODE_READWRITE,
    PUGFS_FILE_MODE_APPEND
} pugfs_file_mode_t;

typedef enum
{
    PUGFS_SEEK_SET,
    PUGFS_SEEK_CUR,
    PUGFS_SEEK_END
} pugfs_seek_mode_t;

typedef enum
{
    PUGFS_FILE_FILE,
    PUGFS_FILE_DIR
} pugfs_file_type_t;

typedef int pugfs_fd;

typedef struct pugfs PUGFS;

struct pugfs_filestat
{
    char name[PUGFS_FILENAME_BYTES + 1];
    pugfs_file_type_t type;
    uint64_t size;
    uint32_t creation_ts;
    uint32_t last_access_ts;
    uint8_t attributes;
};

enum pugfs_error_codes
{
    PUGFS_ERR_OK = 0,
    PUGFS_ERR_INVALID_ARG = -1,
    PUGFS_ERR_NOT_FOUND = -2,
    PUGFS_ERR_NOT_A_FILE = -3,
    PUGFS_ERR_NOT_A_DIR = -4,
    PUGFS_ERR_DIR_NOT_EMPTY = -5,
    PUGFS_ERR_TYPE_MISMATCH = -6,
    PUGFS_ERR_DST_IS_CHILD_OF_SRC = -7,
    PUGFS_ERR_INVALID_FTABLE = -8,
    PUGFS_ERR_NO_MEMORY = -9,
    PUGFS_ERR_WRITE_FAIL = -10,
    PUGFS_ERR_READ_FAIL = -11,
    PUGFS_ERR_STREAM_SEEK_FAIL = -12,
    PUGFS_ERR_NEED_OVERWRITE = -13,
    PUGFS_ERR_ITER_FAIL = -14,
    PUGFS_ERR_UNKNOWN = -100
};

// TODO: add real timestamps 

int pugfs_format(DISK_IMG *img, uint32_t reserved_sectors, uint16_t sectors_per_cluster);
PUGFS* pugfs_mount(DISK_IMG *img);
void pugfs_destroy(PUGFS *fs);

int pugfs_touch(PUGFS *fs, PATH *path);
int pugfs_delete(PUGFS *fs, PATH *path);
int pugfs_trunc(PUGFS *fs, PATH *path, uint64_t new_size);
int pugfs_mkdir(PUGFS *fs, PATH *path);
int pugfs_rmdir(PUGFS *fs, PATH *path);
int pugfs_copy(PUGFS *fs, PATH *src, PATH *dst, int overwrite);
int pugfs_move(PUGFS *fs, PATH *src, PATH *dst, int overwrite);

int pugfs_lsdir_begin(PUGFS *fs, PATH *path);
int pugfs_lsdir_next(PUGFS *fs, struct pugfs_filestat *stat_out); // return 1 if ok, 0 if EOD, <0 if error

pugfs_fd pugfs_fopen(PUGFS *fs, PATH *path, pugfs_file_mode_t mode);
int pugfs_fclose(PUGFS *fs, pugfs_fd fd);
int pugfs_fstat(PUGFS *fs, PATH *path, struct pugfs_filestat *stat_out);
int pugfs_fseek(PUGFS *fs, pugfs_fd fd, int offset, pugfs_seek_mode_t whence);
size_t pugfs_fread(PUGFS *fs, void *dst, size_t size, size_t nmemb, pugfs_fd fd);
size_t pugfs_fwrite(PUGFS *fs, const void *src, size_t size, size_t nmemb, pugfs_fd fd);

#endif