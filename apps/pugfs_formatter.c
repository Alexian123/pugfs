#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "disk_img.h"
#include "pugfs.h"
#include "shell.h"

#define DEFAULT_DRIVE_NUMBER 0

uint32_t sector_size = 0;
uint32_t reserved_sectors = 0;
uint32_t sectors_per_cluster = 0;
const char *image_path = NULL;

int main(int argc, char **argv) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <sector_size> <reserved_sectors> <sectors_per_cluster> <path_to_image> [-f]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sscanf(argv[1], "%u", &sector_size);
    sscanf(argv[2], "%u", &reserved_sectors);
    sscanf(argv[3], "%u", &sectors_per_cluster);
    image_path = argv[4];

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
    if (fs) {
        pugfs_destroy(fs);

        // check for 'force' flag
        if (argc >= 6 && strncmp(argv[5], "-f", 2) == 0) { 
            // force format
            int res = pugfs_format(img, reserved_sectors, (uint16_t)sectors_per_cluster);
            if (res != PUGFS_ERR_OK) {
                fprintf(stderr, "Failed to forcefully format image.\n");
                exit(EXIT_FAILURE);
            }
        } else {
            fprintf(stderr, "Image already contains a PugFS header. Use \"-f\" to force format it.\n");
            exit(EXIT_FAILURE);
        }
    } else {
        int res = pugfs_format(img, reserved_sectors, (uint16_t)sectors_per_cluster);
        if (res != PUGFS_ERR_OK) {
            fprintf(stderr, "Failed to format image.\n");
            exit(EXIT_FAILURE);
        }
    }

    printf("Successfully formatted pugfs image: %s\n", image_path);
    disk_img_close(img);
    return 0;
}