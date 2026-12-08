#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "disk_img.h"
#include "pugfs.h"

#define DEFAULT_DRIVE_NUMBER 0

uint32_t sector_size = 0;
const char *image_path = NULL;
const char *host_file_path = NULL;
const char *target_path = NULL;

int main(int argc, char **argv) {
    
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <sector_size> <path_to_image> <path_to_host_file> <target_pugfs_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sscanf(argv[1], "%u", &sector_size);
    image_path = argv[2];
    host_file_path = argv[3];
    target_path = argv[4];

    if (sector_size < DISK_IMG_MIN_SECTOR_SIZE || sector_size > DISK_IMG_MAX_SECTOR_SIZE || (sector_size % DISK_IMG_MIN_SECTOR_SIZE) != 0) {
        fprintf(stderr, "Invalid sector size: %u\n", sector_size);
        exit(EXIT_FAILURE);
    }

    DISK_IMG *img = disk_img_open(image_path, sector_size, DEFAULT_DRIVE_NUMBER);
    if (!img) {
        fprintf(stderr, "Failed to open image: %s\n", image_path);
        exit(EXIT_FAILURE);
    }

    PUGFS *fs = pugfs_mount(img);
    if (!fs) {
        fprintf(stderr, "Failed to mount image: %s\nPossibly missing or corrupt file system\n", image_path);
        exit(EXIT_FAILURE);
    }

    // open host file
    FILE *host = fopen(host_file_path, "r");
    if (!host) {
        fprintf(stderr, "Failed to open host file: %s\n", host_file_path);
        exit(EXIT_FAILURE);
    }

    // determine host size and allocate buffer
    fseek(host, 0L, SEEK_END);
    int host_size = ftell(host);
    if (host_size <= 0) {
        fclose(host);
        fprintf(stderr, "Invalid or 0 size of host file: %s\n", host_file_path);
        exit(EXIT_FAILURE);
    }
    fseek(host, 0L, SEEK_SET);
    char *buf = malloc(host_size);
    if (!buf) {
        fclose(host);
        fprintf(stderr, "Failed to allocate memory for host file contents: %s\n", host_file_path);
        exit(EXIT_FAILURE);
    }

    // read data from host file into buffer
    if (fread(buf, host_size, 1, host) != 1) {
        fclose(host);
        fprintf(stderr, "Failed to read contents of host file: %s\n", host_file_path);
        exit(EXIT_FAILURE);
    }

    // close host file
    fclose(host);

    // create PATH handle for target file
    PATH *target = path_parse(target_path);
    if (!target_path) {
        fprintf(stderr, "Failed to resolve pugfs target file path: %s\n", target_path);
        exit(EXIT_FAILURE);
    }

    // create file on fs
    int res = pugfs_touch(fs, target);
    if (res != PUGFS_ERR_OK) {
        fprintf(stderr, "Failed to create pugfs target file: %s. Code: %d\n", target_path, res);
        exit(EXIT_FAILURE);
    }

    // opem file on fs
    pugfs_fd fd = pugfs_fopen(fs, target, PUGFS_FILE_MODE_WRITE);
    if (fd <= 0) {
        fprintf(stderr, "Failed to open pugfs target file: %s. Code: %d\n", target_path, (int)fd);
        exit(EXIT_FAILURE);
    }

    // write data from host file to file on fs
    if (pugfs_fwrite(fs, buf, host_size, 1, fd) != 1) {
        fprintf(stderr, "Failed to write data to pugfs target file: %s\n", target_path);
        exit(EXIT_FAILURE);
    }

    // close file on fs
    res = pugfs_fclose(fs, fd);
    if (res != PUGFS_ERR_OK) {
        fprintf(stderr, "Failed to close pugfs target file: %s\n", target_path);
        exit(EXIT_FAILURE);
    }

    free(buf);
    pugfs_destroy(fs);
    disk_img_close(img); 
    return 0;
}