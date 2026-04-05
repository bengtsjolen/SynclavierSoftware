/* Case-insensitive path resolution for Linux (HFS / Synclavier-style trees on case-sensitive FS). */

#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rewrite path in place to use on-disk spelling (per-component match via readdir). */
void posix_case_fold_path(char *inout, size_t cap);

#ifdef __cplusplus
}
#endif
