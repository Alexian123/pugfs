# PATH API Reference

This document describes the public API declared in `path.h`.

## Constants

| Constant | Value | Description |
|---|---:|---|
| `PATH_MAX_LEN` | `128` | Maximum path length, in bytes. |
| `PATH_MAX_TOKEN_LEN` | `16` | Maximum token length, in bytes. |
| `PATH_MAX_TOKENS` | `8` | Maximum number of path tokens. |
| `PATH_ROOT_DELIMITER` | `':'` | Delimiter following the drive number. |
| `PATH_TOKEN_DELIMITER` | `'/'` | Delimiter separating path tokens. |


## Types
-   `PATH`: opaque path handle.
-   `PATH_TOKEN`: opaque handle to part of a path.

## Memory ownership

The following functions allocate memory for a new `PATH` object:

- `path_parse()`
- `path_parse_relative()`
- `path_get_parent_path()`

The caller is responsible for releasing each returned object using `path_destroy()`.

Token accessors return `PATH_TOKEN *` pointers. These should be treated as borrowed references. Do not free them independently unless the implementation explicitly documents otherwise.

## Functions

### `int path_is_valid(const char *path)`

Checks whether a string satisfies the path format and length rules.
- Example of a valid path: `1/foo/bar/baz`
- Example of the shortest valid path: `0:/`

**Arguments**
- `path`: Null-terminated path string to validate.

**Returns**
- `0`: Path is invalid.
- `1`: Path is valid.

### `PATH *path_parse(const char *path)`

Parses an absolute path string and allocates a new `PATH` object.

**Arguments**
- `path`: Path string to parse.

**Returns**
- Pointer to the newly allocated `PATH` on success.
- `NULL` on failure.

### `PATH *path_parse_relative(PATH *root, const char *path)`

Parses a path relative to a supplied root path and allocates a new `PATH` object.

**Arguments**
- `root`: Root/base path against which the relative path is interpreted.
- `path`: Relative path string to parse.

**Returns**
- Pointer to the newly allocated `PATH` on success.
- `NULL` on failure.

### `PATH *path_get_parent_path(PATH *p)`

Creates a new path representing the parent of the supplied path.

**Arguments**
- `p`: Path whose parent is requested.

**Returns**
- Pointer to a newly allocated parent `PATH` on success.
- `NULL` on failure.

### `void path_destroy(PATH *p)`

Releases a `PATH` object allocated by the path API.

**Arguments**
- `p`: Path object to destroy.

**Returns**
- No return value.

### `int path_to_string(PATH *p, char *out)`

Converts a parsed path object into its string representation.

**Arguments**
- `p`: Path object to convert.
- `out`: Caller-provided output buffer. The buffer must be large enough for the resulting string, including the terminating null byte.

**Returns**
- `0` on success.
- `-1` on failure.

### `int path_equals(PATH *p1, PATH *p2)`

Compares two paths for equality.

**Arguments**
- `p1`: First path.
- `p2`: Second path.

**Returns**
- `1`: Paths are equal.
- `0`: Paths are not equal.
- `-1`: Invalid arguments.

### `int path_is_child_of(PATH *p1, PATH *p2)`

Checks whether `p1` is a child or descendant of `p2`.

**Arguments**
- `p1`: Candidate child/descendant path.
- `p2`: Candidate parent path.

**Returns**
- `1`: `p1` is a child or descendant of `p2`.
- `0`: It is not.
- `-1`: Invalid arguments.

### `int path_get_drive_number(PATH *p)`

Gets the drive number associated with a parsed path.

**Arguments**
- `p`: Path object.

**Returns**
- A single-digit number representing the drive number on success.
- `-1` on invalid argument.

### `int path_get_number_of_tokens(PATH *p)`

Gets the number of path tokens in a parsed path.

**Arguments**
- `p`: Path object.

**Returns**
- Number of tokens in the path.
- `-1` on invalid argument.

### `PATH_TOKEN *path_get_token_at(PATH *p, int index)`

Gets the token at a specified index.

**Arguments**
- `p`: Path object.
- `index`: Zero-based token index, unless the implementation specifies otherwise.

**Returns**
- Pointer to the requested token.
- `NULL` on invalid arguments.

### `PATH_TOKEN *path_get_first_token(PATH *p)`

Gets the first token in a path.

**Arguments**
- `p`: Path object.

**Returns**
- Pointer to the first token.
- `NULL` on invalid argument.

### `PATH_TOKEN *path_get_last_token(PATH *p)`

Gets the last token in a path.

**Arguments**
- `p`: Path object.

**Returns**
- Pointer to the last token.
- `NULL` on invalid argument.

### `PATH_TOKEN *path_get_next_token(PATH *p, PATH_TOKEN *pt)`

Gets the token following a supplied token in a path.

**Arguments**
- `p`: Path object containing the token.
- `pt`: Current token.

**Returns**
- Pointer to the next token.
- `NULL` on invalid arguments or lack of a next token.

### `const char *path_get_token_text(PATH_TOKEN *pt)`

Returns a pointer to the text of a token.

**Arguments**
- `pt`: Token whose text is requested.

**Returns**
- Pointer to a null-terminated token string.
- `NULL` on invalid arguments.

The returned pointer should be treated as borrowed. Do not modify or free it!

### `char *path_copy_token_text(PATH_TOKEN *pt, char *out)`

Copies a token's text into a caller-provided buffer.

**Arguments**
- `pt`: Token whose text is copied.
- `out`: Destination buffer. It must be large enough for the token text and its terminating null byte. Ensure it can hold at least `PATH_MAX_TOKEN_LEN` bytes.

**Returns**
- `out` on success.
- `NULL` on invalid argument.