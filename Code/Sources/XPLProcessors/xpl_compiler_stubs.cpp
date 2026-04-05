/* Stubs for IDE-hosted compiler hooks (in-memory inserts). Command-line xpl uses disk only. */

#include "XPLCompiler.h"

short locate_include_file(void *, const char *, char **, void **, FSSpec *) { return 0; }

void release_include_file(void *, void *) {}

void report_error_string(void *, long, long, void *) {}

int main(int argc, char *argv[]) { return compiler_main(argc, argv); }
