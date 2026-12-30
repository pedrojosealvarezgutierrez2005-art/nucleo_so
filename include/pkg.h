#ifndef PKG_H
#define PKG_H
#include "types.h"
int pkg_install(const char *path);
int pkg_remove(const char *name);
int pkg_verify(const char *name);
#endif
