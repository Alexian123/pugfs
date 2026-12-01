# PugFS API Reference

PugFS is a filesystem library operating on a `DISK_IMG` disk-image abstraction. This document describes the public API with its arguments, behavior, and return values.

## Table of contents

- [Formatting, mounting, and lifetime](#formatting-mounting-and-lifetime)
- [Filesystem operations](#filesystem-operations)
- [Directory iteration](#directory-iteration)
- [File operations](#file-operations)
- [Types and conventions](#types-and-conventions)

---

## Formatting, mounting, and lifetime

### `pugfs_format`

```c
int pugfs_format(DISK_IMG *img, uint32_t reserved_sectors, uint16_t sectors_per_cluster);
```

Formats the disk image with a new PugFS filesystem. Existing data on the image may be overwritten.

**Arguments**

| Argument | Description |
|---|---|
| `img` | Disk image to format. |
| `reserved_sectors` | Number of sectors reserved between the filesystem header and FTable/data regions, according to the PugFS layout. |
| `sectors_per_cluster` | Number of sectors comprising a data cluster. Must be valid for the image and filesystem layout. |

**Behavior**
- Initializes filesystem metadata and structures on the disk image.
- Establishes the FTable, data region, and root-directory structures.
- The image must be suitable for the requested filesystem geometry.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_mount`

```c
PUGFS* pugfs_mount(DISK_IMG *img);
```

Mounts an existing PugFS filesystem from a disk image and returns a filesystem context.

**Arguments**

| Argument | Description |
|---|---|
| `img` | Disk image containing a PugFS filesystem. |

**Behavior**
- Reads and validates the filesystem metadata.
- Initializes the in-memory filesystem context used by subsequent API calls.

**Returns**
- Non-`NULL`: pointer to a mounted filesystem context.
- `NULL`: mount failed (e.g. invalid filesystem, malformed metadata, or I/O error).

### `pugfs_destroy`

```c
void pugfs_destroy(PUGFS *fs);
```

Releases the in-memory resources associated with a mounted filesystem context.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Filesystem context to destroy. |

**Behavior**
- Releases resources owned by the filesystem context.

**Returns**
- No return value.

---

## Filesystem operations

### `pugfs_touch`

```c
int pugfs_touch(PUGFS *fs, PATH *path);
```

Creates a new empty file at the specified path or updates the last access timestamp on an existing file.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path at which the file should be touched or created. |

**Behavior**
- Creates a file entry at `path`.
- The parent directory must exist and the path must be valid.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_delete`

```c
int pugfs_delete(PUGFS *fs, PATH *path);
```

Deletes a file at the specified path.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the file to delete. |

**Behavior**
- Removes the file's directory entry.
- Releases the file's allocated cluster chain.
- Intended for files; directory removal is handled by `pugfs_rmdir()`.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_trunc`

```c
int pugfs_trunc(PUGFS *fs, PATH *path, uint64_t new_size);
```

Shrinks an existing file to the specified size.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the file to truncate. |
| `new_size` | Desired logical file size in bytes. |

**Behavior**
- If the file is larger than `new_size`, releases clusters beyond the retained portion of the file's cluster chain and updates the file's logical size.
- PugFS retains at least one allocated cluster for a file, including an empty file.
- This implementation is shrink-only: it does not extend a file when `new_size` is larger than or equal to the current size.
- If the file is already at or below `new_size`, no change is made.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_mkdir`

```c
int pugfs_mkdir(PUGFS *fs, PATH *path);
```

Creates a directory at the specified path.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the directory to create. |

**Behavior**
- Creates a directory entry and initializes the directory's contents/structure.
- The parent directory must exist and the path must be valid.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_rmdir`

```c
int pugfs_rmdir(PUGFS *fs, PATH *path);
```

Removes an empty directory at the specified path.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the directory to remove. |

**Behavior**
- Removes the directory entry and releases the directory's allocated cluster chain.
- Directory must be empty.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_copy`

```c
int pugfs_copy(PUGFS *fs, PATH *src, PATH *dst, int overwrite);
```

Copies a file or directory from `src` to `dst`.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `src` | Source path. |
| `dst` | Destination path. |
| `overwrite` | Whether an existing destination may be replaced. The accepted values are `1` for true and `0` for false. |

**Behavior**
- Copies the source object to the destination.
- Directory copies will recursively copy contained files and directories.
- Existing destination handling depends on `overwrite`.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_move`

```c
int pugfs_move(PUGFS *fs, PATH *src, PATH *dst, int overwrite);
```

Moves or renames a file or directory from `src` to `dst`.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `src` | Source path. |
| `dst` | Destination path. |
| `overwrite` | Whether an existing destination may be replaced. The accepted values are `1` for true and `0` for false. |

**Behavior**
- Moves/renames the source object to the destination.
- Existing destination handling depends on `overwrite`.
- The implementation ensures the move does not violate filesystem directory/path constraints.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

---

## Directory iteration

### `pugfs_lsdir_begin`

```c
int pugfs_lsdir_begin(PUGFS *fs, PATH *path);
```

Initializes directory iteration for the directory at `path`.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the directory to enumerate. |

**Behavior**
- Initializes the filesystem's directory-iteration state for the requested directory.
- Must be called before retrieving entries with `pugfs_lsdir_next()`.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_lsdir_next`

```c
int pugfs_lsdir_next(PUGFS *fs, struct pugfs_filestat *stat_out);
```

Retrieves the next directory entry from the directory currently being iterated.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context containing the active iterator. |
| `stat_out` | Optional output pointer populated with information about the next entry. |

**Behavior**
- Advances the active directory iterator.
- Populates `stat_out` if the pointer is not `NULL` with the next entry's file information.
- Iteration is initialized by `pugfs_lsdir_begin()`.
- Reaching the end of the directory is not an error.

**Returns**
- `1`: an entry was returned successfully.
- `0`: end of directory (EOD).
- Negative value: error code on failure.

---

## File operations

### `pugfs_fopen`

```c
pugfs_fd pugfs_fopen(PUGFS *fs, PATH *path, pugfs_file_mode_t mode);
```

Opens a file and allocates a PugFS file descriptor.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the file to open. |
| `mode` | Requested access mode (such as read, write, read/write, or append), as defined by `pugfs_file_mode_t`. |

**Behavior**
- Opens the file and initializes its descriptor state and byte position.
- Access restrictions depend on the selected mode.
- Append mode writes at the end of the file regardless of the descriptor's seek position.

**Returns**
- Valid `pugfs_fd`: success.
- Negative value: error code on failure.

### `pugfs_fclose`

```c
int pugfs_fclose(PUGFS *fs, pugfs_fd fd);
```

Closes an open file descriptor.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `fd` | Descriptor returned by `pugfs_fopen()`. |

**Behavior**
- Releases the descriptor slot and its associated in-memory state.
- The underlying file remains on the filesystem.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_fstat`

```c
int pugfs_fstat(PUGFS *fs, PATH *path, struct pugfs_filestat *stat_out);
```

Retrieves file or directory metadata for a path.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `path` | Path of the object whose metadata is requested. |
| `stat_out` | Output pointer populated with the object's metadata. |

**Behavior**
- Retrieves metadata for the object at `path`.
- Does not read the file's content.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_fseek`

```c
int pugfs_fseek(PUGFS *fs, pugfs_fd fd, int offset, pugfs_seek_mode_t whence);
```

Changes the byte position of an open file descriptor.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `fd` | Open file descriptor. |
| `offset` | Signed byte offset applied according to `whence`. |
| `whence` | Origin for the seek (e.g. beginning, current position, or end of file), as defined by `pugfs_seek_mode_t`. |

**Behavior**
- Updates the descriptor's byte position.
- Seeking exactly at EOF is permitted, but not beyond it; subsequent writes will extend the file.
- The seek position is not itself a file-size change.

**Returns**
- `PUGFS_ERR_OK`: success.
- Negative value: error code on failure.

### `pugfs_fread`

```c
size_t pugfs_fread(PUGFS *fs, void *dst, size_t size, size_t nmemb, pugfs_fd fd);
```

Reads up to `nmemb` elements, each `size` bytes, from an open file.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `dst` | Destination buffer for the data read. |
| `size` | Size in bytes of each element. |
| `nmemb` | Number of elements requested. |
| `fd` | Open descriptor with read permission. |

**Behavior**
- Reads from the descriptor's current byte position.
- Does not read past the logical end of file.
- Advances the descriptor position by the number of bytes read.
- Returns complete elements read; if fewer than `nmemb` elements are available, the result may be smaller than requested.
- A zero `size` or `nmemb` results in no data being read.

**Returns**
- Number of complete elements read.
- `0`: no elements read or operation rejected/failed. The current API does not distinguish EOF from errors through this return value.

### `pugfs_fwrite`

```c
size_t pugfs_fwrite(PUGFS *fs, const void *src, size_t size, size_t nmemb, pugfs_fd fd);
```

Writes up to `nmemb` elements, each `size` bytes, to an open file.

**Arguments**

| Argument | Description |
|---|---|
| `fs` | Mounted filesystem context. |
| `src` | Source buffer containing data to write. |
| `size` | Size in bytes of each element. |
| `nmemb` | Number of elements requested. |
| `fd` | Open descriptor with write permission. |

**Behavior**
- Writes from the descriptor's current byte position, except in append mode, which writes at the file's current end.
- May allocate additional clusters as required.
- Updates the descriptor's byte position according to the number of elements written.
- Increases the file's logical size if the write extends beyond the existing EOF. Ordinary writes do not shrink a file.
- A zero `size` or `nmemb` results in no data being written.

**Returns**
- Number of complete elements written.
- `0`: no elements written or operation rejected/failed. The current API does not distinguish errors through this return value.

---

## Types and conventions

- `PUGFS`: mounted filesystem context.
- `DISK_IMG`: disk-image abstraction used by PugFS.
- `PATH`: parsed/validated path representation used by the API.
- `pugfs_fd`: filesystem file-descriptor handle.
- `pugfs_file_mode_t`: file-open mode enumeration.
- `pugfs_seek_mode_t`: seek-origin enumeration.
- `struct pugfs_filestat`: metadata structure returned by listing/stat operations.

### General conventions

- Most integer-returning functions use `PUGFS_ERR_OK` for success and negative values for failure, unless explicitly documented otherwise.
- `pugfs_lsdir_next()` uses `1` for an entry, `0` for end-of-directory, and a negative value for errors.
- `pugfs_fread()` and `pugfs_fwrite()` return the number of complete elements processed; `0` can mean no progress or failure.
- Unless otherwise stated, arguments such as `fs`, `path`, and output pointers must be valid.

### Error codes

| Code | Enum entry |
|---:|---|
| 0 | `PUGFS_ERR_OK` |
| -1 | `PUGFS_ERR_INVALID_ARG` |
| -2 | `PUGFS_ERR_NOT_FOUND` |
| -3 | `PUGFS_ERR_NOT_A_FILE` |
| -4 | `PUGFS_ERR_NOT_A_DIR` |
| -5 | `PUGFS_ERR_DIR_NOT_EMPTY` |
| -6 | `PUGFS_ERR_TYPE_MISMATCH` |
| -7 | `PUGFS_ERR_DST_IS_CHILD_OF_SRC` |
| -8 | `PUGFS_ERR_INVALID_FTABLE` |
| -9 | `PUGFS_ERR_NO_MEMORY` |
| -10 | `PUGFS_ERR_WRITE_FAIL` |
| -11 | `PUGFS_ERR_READ_FAIL` |
| -12 | `PUGFS_ERR_STREAM_SEEK_FAIL` |
| -13 | `PUGFS_ERR_NEED_OVERWRITE` |
| -14 | `PUGFS_ERR_ITER_FAIL` |
| -100 | `PUGFS_ERR_UNKNOWN` |