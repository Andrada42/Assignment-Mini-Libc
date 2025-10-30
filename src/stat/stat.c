// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	/* TODO (done): Implement stat(). */
	// OBS: restrict => path este singurul mod prin care se va accesa memoria pe durata vietii pointerului
	// Completeaza structura la care pointeaza buf cu
	// informatii despre fisier-ul de la calea transmisa prin path.
	long ret = syscall(__NR_stat, path, buf);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return 0;
}
