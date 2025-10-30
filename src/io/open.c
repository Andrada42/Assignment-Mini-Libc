// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO (done): Implement open system call. */
	// ... => poate fi sau nu transmise permisiunile
	// Daca fisierul nu exista, trebuie creat => flag

	mode_t mode = 0;	// permisiunile fisierului
	va_list args;		// parametrii functiei

	// O_CREAT = bit din flags ce spune kernel-ului sa creeze fisierul daca nu exista
	// In caz ca nu exista fisierul:
	// Daca bitul e 1 => creeaza fisieul cu permisiunile din mode (mode e necesar)
	// Daca bitul e 0 => open returneaza -1 => errno = ENOENT

	if (flags & O_CREAT) {		// Daca bitul O_CREAT e 1 in flags transmis ca parametru
		va_start(args, flags);	// Se initializeaza lista de argumente de la ultimul parametru fix
		mode = va_arg(args, mode_t);	// Ia urmatorul argument
		va_end(args);
	}

	long ret = syscall(__NR_open, filename, flags, mode);	// apelam syscall-ul

	if (ret < 0) {
        errno = -ret;
        return -1;
    }

    return (int)ret;	// Daca a avut succes => ret = descriptorul de fisier (nr >= 0 si mici)
	// OBS: fd1 = open("fisier1", O_RDONLY)	=> fd1 = 3 (0, 1 si 2 sunt by default deschise si ocupate deja)
	//		fd2 = open("fisier2", O_RDONLY)	=> fd2 = 4
	//		etc.
}
