# pugfs

## Table of contents

- [Introduction](#introduction)
- [Creating a disk image](#creating-a-disk-image)
- [Building and running the shell](#building-and-running-the-shell)
- [Running without the makefile](#running-without-the-makefile)
- [Disk layout](#disk-layout)
- [API Documentation](#api-documentation)

---

## Introduction

PugFS is a very simple filesystem created for the mops-os project. It is similar to the FAT filesystem, with some simplifications and quality of life improvements. 

This repository contains the PugFS library, an interactive shell, and utilities for working with disk images and paths. 

The main program runs the shell, which can be used to manage the files in disk images formatted with pugfs. Typing **help** inside the shell will provide a list of all the available commands.

---

## Creating a disk image

An image can be created manually with **dd**, or by calling the following script with the output file path as an argument:
```sh
./scripts/create_empty_image.sh test.img
```

---

## Building and running the shell

The path *./test.img* is hardcoded in the makefile for testing purposes. Using a different path will require editing the makefile or running the program manually.

```sh
make clean run
```

The program will try to mount the provided image file. If it cannot find a valid pugfs header at the beginning of the image, the program will ask the user for permission to format it. After formatting, the image will be mounted and the shell will start.

---

## Running without the makefile

```sh
pugfs 512 ./test.img
```

The first argument represents the sector size (in bytes) required by the disk image utility. It must be a multiple of *512*, but no larger than *4096*.

The second argument represents the path to the disk image file. Ideally, it should be large enough to contain at least 200 sectors and its contents should be zeroed before attempting to format it.

---

## Disk layout

### Sections

1. Boot sector containing the header
2. Reserved sectors
3. File Table
4. Raw file data, including the root directory

### Header
```c
struct pugfs_header
{
    uint8_t padding[3];                 // short jump + nop (on bootable disks)
    uint32_t magic;                     // 0xBEEFFEED
    uint16_t version;
    uint16_t sector_size;
    uint16_t sectors_per_cluster;       // for data region
    uint16_t header_size;
    uint16_t flags;
    uint32_t total_sectors;             // total sectors in the image
    uint32_t reserved_sectors;          // number of reserved sectors including the header
    uint32_t ftable_start_sector;       // start of the File Table (LBA)
    uint32_t ftable_sectors;            // size of the FTable
    uint32_t data_start_sector;         // start of the data region (LBA)
    uint32_t data_sectors;              // size of the data region
    uint32_t root_dir_starting_index;   // index into the FTable
    uint32_t checksum;
} __attribute__((packed));
```

### File Table

- 1 DW entry per cluster
- Entry 0 is reserved so the index can start at 1

| Ftable Value | Meaning |
|---|---|
| `0x00000000` | Free |
| `0xFFFFFFFC` | End of chain |
| `0xFFFFFFFD` | Reserved |
| `0xFFFFFFFE` | Bad cluster |
| `0xFFFFFFFF` | Invalid/unallocated reference |
| `0x00000001` – `0xFFFFFFFB` | Next cluster index |

### Directories

- Contain directory entry items
- Entry names must be padded with null bytes
- Entries must never cross cluster boundaries

```c
struct pugfs_dir_entry
{
    uint8_t name[PUGFS_FILENAME_BYTES];  // 32 bytes including null terminator
    uint16_t attributes;                 // 2 bytes
    uint8_t type;                        // 1 byte
    uint32_t size_lo;                    // 4 bytes
    uint32_t size_hi;                    // 4 bytes
    uint32_t creation_ts;                // 4 bytes
    uint32_t last_access_ts;             // 4 bytes
    uint32_t starting_cluster_index;     // 4 bytes
    uint8_t reserved[9];                 // 9 bytes
} __attribute__((packed));               // total 64 bytes
```

| Entry Type | Meaning |
|---|---|
| `0xFF` | End of directory |
| `0xFE` | Bad entry |
| `0xFD` | Directory |
| `0xFC` | Regular file |

---

## API Documentation

- [PugFS API Reference](docs/PugFS_API.md)
- [Disk Image API Reference](docs/Disk_Img_API.md)
- [Path API Reference](docs/Path_API.md)