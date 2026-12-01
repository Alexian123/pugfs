# Disk Image API Reference

This document describes the public API declared in `disk_img.h`.

## Constants

-   `DISK_IMG_MIN_SECTOR_SIZE`: minimum supported sector size (512
    bytes).
-   `DISK_IMG_MAX_SECTOR_SIZE`: maximum supported sector size (4096
    bytes).

## Types

-   `DISK_IMG`: opaque disk-image handle.
-   `DISK_IMG_STREAM`: opaque stream handle associated with a disk
    image.

## `disk_img_open`

``` c
DISK_IMG* disk_img_open(const char *path, uint32_t sector_size, int drive_no);
```

Initializes a disk-image handle for the image at
`path`, using the specified sector size and drive number. Under the hood,
it uses the standard libc file io functions.

### Arguments

-   `path`: path to the disk-image file.
-   `sector_size`: sector size in bytes; supported values are expected
    to be within `DISK_IMG_MIN_SECTOR_SIZE` and
    `DISK_IMG_MAX_SECTOR_SIZE` and be a multiple of `DISK_IMG_MIN_SECTOR_SIZE`.
-   `drive_no`: drive number associated with the image; must be a positive single-digit value.

### Returns

-   A valid `DISK_IMG*` on success.
-   `NULL` on failure.

## `disk_img_close`

``` c
void disk_img_close(DISK_IMG *img);
```

Closes the disk-image handle and releases its resources.

### Arguments

-   `img`: disk-image handle to close.

### Returns

-   No return value.

## `disk_img_get_drive_no`

``` c
int disk_img_get_drive_no(DISK_IMG *img);
```

Retrieves the drive number associated with the image.

### Arguments

-   `img`: disk-image handle.

### Returns

-   The drive number on success.
-   `-1` on invalid argument.

## `disk_img_get_sector_size`

``` c
int disk_img_get_sector_size(DISK_IMG *img);
```

Retrieves the image's sector size in bytes.

### Arguments

-   `img`: disk-image handle.

### Returns

-   Sector size in bytes on success.
-   `-1` on invalid argument.

## `disk_img_get_total_sectors`

``` c
int disk_img_get_total_sectors(DISK_IMG *img);
```

Retrieves the total number of sectors in the disk image.

### Arguments

-   `img`: disk-image handle.

### Returns

-   Total sector count on success.
-   `-1` on invalid argument.

## `disk_img_read_sectors`

``` c
int disk_img_read_sectors(DISK_IMG *img, uint32_t lba, int count, void *dst);
```

Reads one or more sectors from the disk image into the destination
buffer.

### Arguments

-   `img`: disk-image handle.
-   `lba`: starting logical block address (sector index).
-   `count`: number of sectors to read.
-   `dst`: destination buffer, sized to hold `count` sectors.

### Returns

-   The number of sectors read or `-1` if arguments are not valid.

## `disk_img_write_sectors`

``` c
int disk_img_write_sectors(DISK_IMG *img, uint32_t lba, int count, const void *src);
```

Writes one or more sectors from the source buffer to the disk image.

### Arguments

-   `img`: disk-image handle.
-   `lba`: starting logical block address (sector index).
-   `count`: number of sectors to write.
-   `src`: source buffer, containing data for `count` sectors.

### Returns

-   The number of sectors written or `-1` if arguments are not valid.

## `disk_img_stream_create`

``` c
DISK_IMG_STREAM* disk_img_stream_create(DISK_IMG *img);
```

Creates a stream associated with the disk image, for sequential or
position-based byte/sector access.

### Arguments

-   `img`: disk-image handle to associate with the stream.

### Returns

-   A valid `DISK_IMG_STREAM*` on success.
-   `NULL` on failure.

## `disk_img_stream_destroy`

``` c
void disk_img_stream_destroy(DISK_IMG_STREAM *stream);
```

Destroys the stream and releases its resources. It does not necessarily
close the underlying disk image.

### Arguments

-   `stream`: stream to destroy.

### Returns

-   No return value.

## `disk_img_stream_seek`

``` c
int disk_img_stream_seek(DISK_IMG_STREAM *stream, uint32_t sector, uint32_t offset);
```

Sets the stream position to the specified sector and byte offset within
that sector.

### Arguments

-   `stream`: stream to reposition.
-   `sector`: sector index (LBA).
-   `offset`: byte offset within the sector; must be within that sector.

### Returns

-   `0` on success.
-   `-1` on invalid arguments.

## `disk_img_stream_get_pos`

``` c
int disk_img_stream_get_pos(DISK_IMG_STREAM *stream, uint32_t *sector_out, uint32_t *offset_out);
```

Retrieves the current stream position.

### Arguments

-   `stream`: stream whose position is queried.
-   `sector_out`: output pointer for the current sector.
-   `offset_out`: output pointer for the byte offset within that sector.

### Returns

-   `0` on success.
-   `-1` on invalid arguments.

## `disk_img_stream_advance`

``` c
void disk_img_stream_advance(DISK_IMG_STREAM *stream, uint32_t count);
```

Advances the stream position by `count` bytes, automatically crossing
sector boundaries as needed.

### Arguments

-   `stream`: stream to advance.
-   `count`: number of bytes to advance.

### Returns

-   No return value.

## `disk_img_stream_read_bytes`

``` c
int disk_img_stream_read_bytes(DISK_IMG_STREAM *stream, int count, void *dst);
```

Reads `count` bytes from the current stream position into `dst`,
advancing the stream as bytes are read.

### Arguments

-   `stream`: stream to read from.
-   `count`: number of bytes to read.
-   `dst`: destination buffer for the read data.

### Returns

-   The number of bytes read or `-1` if the arguments are invalid.

## `disk_img_stream_write_bytes`

``` c
int disk_img_stream_write_bytes(DISK_IMG_STREAM *stream, int count, const void *src);
```

Writes `count` bytes from `src` at the current stream position,
advancing the stream as bytes are written.

### Arguments

-   `stream`: stream to write to.
-   `count`: number of bytes to write.
-   `src`: source buffer containing the bytes.

### Returns

-   The number of bytes written or `-1` if the arguments are invalid.

## `disk_img_stream_read_sectors`

``` c
int disk_img_stream_read_sectors(DISK_IMG_STREAM *stream, int count, void *dst);
```

Reads `count` sectors starting at the stream's current sector position
into `dst`. Sector-oriented access is expected to operate at sector
boundaries.

### Arguments

-   `stream`: stream to read from.
-   `count`: number of sectors to read.
-   `dst`: destination buffer sized to hold `count` sectors.

### Returns

-   The number of sectors read or `-1` if the arguments are invalid.

## `disk_img_stream_write_sectors`

``` c
int disk_img_stream_write_sectors(DISK_IMG_STREAM *stream, int count, const void *src);
```

Writes `count` sectors starting at the stream's current sector position
from `src`. Sector-oriented access is expected to operate at sector
boundaries.

### Arguments

-   `stream`: stream to write to.
-   `count`: number of sectors to write.
-   `src`: source buffer containing `count` sectors.

### Returns

-   The number of sectors written or `-1` if the arguments are invalid.

------------------------------------------------------------------------

## Notes

-   Sector positions are expressed as logical block addresses (LBAs).
-   Stream byte offsets are offsets within a sector, not absolute byte
    offsets within the image.