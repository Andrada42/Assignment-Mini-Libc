// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int ftruncate(int fd, off_t length)
{
	/* TODO (done): Implement ftruncate(). */
	// Modifica dimensiunea unui fisier prin file descriptor
	long ret = syscall(__NR_ftruncate, fd, length);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return (int)ret;	// Succes => ret = 0
}
