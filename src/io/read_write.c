// SPDX-License-Identifier: BSD-3-Clause

#include <internal/io.h>		// Header-ul unde sunt declarate functiile write() si close()
#include <internal/syscall.h>
#include <internal/types.h>	 	// Pentru tipuri precum size_t
#include <errno.h>

ssize_t write(int fd, const void *buf, size_t len)
{
	int ret = syscall(__NR_write, fd, buf, len);
	// ret = numarul de bytes scrisi la succes (>= 0)
	// 		 cod de eroare (< 0) la eșec (ex: -EIO, -EBADF, -ENOMEM)
	
	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return ret;
}

ssize_t read(int fd, void *buf, size_t len)
{
	int ret =  syscall(__NR_read, fd, buf, len);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return ret;
}
