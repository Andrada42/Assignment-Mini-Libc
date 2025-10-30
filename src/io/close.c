// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>		// Header-ul unde e declarata functia close()
#include <internal/syscall.h>	// Pentru a ne folosi de syscall()
#include <stdarg.h>		// Pentru nr de parametrii variabil in functii
#include <errno.h>		// Pentru a seta coduri de eroare

int close(int fd)
{
	/* TODO (done): Implement close(). */
	long ret = syscall(__NR_close, fd);

	if (ret < 0) {
		errno = -ret;
        return -1;
	}

	return (int)ret;	// Daca a avut succes => ret = 0
}
