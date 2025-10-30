// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

off_t lseek(int fd, off_t offset, int whence)
{
	/* TODO (done): Implement lseek(). */
	// Muta cursorul (offset-ul fisierului)
	// offset = nr. de bytes
	// whence = SEEK_SET/SEEK_CUR/SEEK_END
	long ret = syscall(__NR_lseek, fd, offset, whence);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return (off_t)ret;	// Noul offset al fisierului
}
