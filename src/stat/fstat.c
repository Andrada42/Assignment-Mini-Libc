// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	/* TODO (done): Implement fstat(). */
	// Completeaza structura la care pointeaza st cu
	// informatii despre fisier-ul din file descriptor.
	long ret = syscall(__NR_fstat, fd, st);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return 0;
}
