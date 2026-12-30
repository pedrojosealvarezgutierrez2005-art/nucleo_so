#include "pkg.h"
#include "fat.h"
#include "types.h"
int pkg_install(const char *path){ (void)path; /* tar.gz parse not implemented */ return 0; }
int pkg_remove(const char *name){ (void)name; return 0; }
int pkg_verify(const char *name){ (void)name; return 0; }
