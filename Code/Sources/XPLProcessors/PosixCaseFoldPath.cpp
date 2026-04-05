/* Walk each path component and replace with a directory entry that matches case-insensitively. */

#include "PosixCaseFoldPath.h"

#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

static void fold_component_in_dir(const char *dir_path, const char *want, char *out, size_t outsz)
{
	if (!want[0]) {
		out[0] = 0;
		return;
	}
	if (strcmp(want, ".") == 0 || strcmp(want, "..") == 0) {
		strncpy(out, want, outsz - 1);
		out[outsz - 1] = 0;
		return;
	}

	DIR *d = opendir(dir_path);
	if (!d) {
		strncpy(out, want, outsz - 1);
		out[outsz - 1] = 0;
		return;
	}

	struct dirent *e;
	while ((e = readdir(d))) {
		if (strcasecmp(e->d_name, want) == 0) {
			strncpy(out, e->d_name, outsz - 1);
			out[outsz - 1] = 0;
			closedir(d);
			return;
		}
	}
	closedir(d);
	strncpy(out, want, outsz - 1);
	out[outsz - 1] = 0;
}

void posix_case_fold_path(char *inout, size_t cap)
{
	if (!inout || cap < 2 || !inout[0])
		return;

	char buf[PATH_MAX];
	strncpy(buf, inout, sizeof buf - 1);
	buf[sizeof buf - 1] = 0;

	/* Trim trailing slashes (except root). */
	size_t L = strlen(buf);
	while (L > 1 && buf[L - 1] == '/') {
		buf[L - 1] = 0;
		L--;
	}

	char *slash = strrchr(buf, '/');
	if (slash) {
		char *base = slash + 1;
		if (!*base) {
			strncpy(inout, buf, cap - 1);
			inout[cap - 1] = 0;
			return;
		}

		*slash = 0;

		char parent_buf[PATH_MAX];
		if (slash == buf) {
			/* "/name" */
			strcpy(parent_buf, "/");
		} else if (buf[0] == 0) {
			strcpy(parent_buf, ".");
		} else {
			strncpy(parent_buf, buf, sizeof parent_buf - 1);
			parent_buf[sizeof parent_buf - 1] = 0;
			posix_case_fold_path(parent_buf, sizeof parent_buf);
		}

		const char *parent = parent_buf;
		if (parent_buf[0] == '/' && parent_buf[1] == 0)
			parent = "/";

		char folded[NAME_MAX + 1];
		fold_component_in_dir(parent, base, folded, sizeof folded);

		if (slash == buf)
			snprintf(inout, cap, "/%s", folded);
		else if (parent_buf[0])
			snprintf(inout, cap, "%s/%s", parent_buf, folded);
		else
			snprintf(inout, cap, "%s", folded);
	} else {
		char folded[NAME_MAX + 1];
		fold_component_in_dir(".", buf, folded, sizeof folded);
		strncpy(inout, folded, cap - 1);
		inout[cap - 1] = 0;
	}
}
