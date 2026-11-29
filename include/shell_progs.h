#ifndef __SHELL_PROGS_H
#define __SHELL_PROGS_H

#include "pugfs.h"
#include "path.h"

int cat(PUGFS *fs, PATH *file);

int echo(PUGFS *fs, PATH *file, int overwrite, const char *text);

#endif