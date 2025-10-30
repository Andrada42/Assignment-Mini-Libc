// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO (done): Implement mmap(). */
	// Mapeaza undeva (la *addr daca e posibil) in VAS (Virtual Address Space) fisierul din fd
	// length = dimesiunea de mapat (in bytes)
	// prot = permisiuni (fiecare combinatie de biti inseamna ceva), 0 - 4
	// flags = setari de mapare
	// fd = file descriptor-ul fisierului
	// offset = de unde in fisier incepe maparea

	long ret = syscall(__NR_mmap, addr, length, prot, flags, fd, offset);
	// OBS:
	// ret > 0 => 	ret va fi incarcat cu un numar ce castat la
	// 		 	  	(void *)e fix adresa la care a avut loc maparea
	// ret < 0 => 	syscall-ul a esuat si ret = -cod_eroare

	if (ret < 0) {
		errno = -ret;
		return MAP_FAILED;	// Esuat
	}

	return (void *)ret;		// Adresa din VAS la care s-a reusit maparea (poate sa difere de addr)
}

void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO (done): Implement mremap(). */
	// Mareste/micsoreaza o regiune de memorie din VAS deja mapata

	long ret = syscall(__NR_mremap, old_address, old_size, new_size, flags);

	if (ret < 0) {
		errno = -ret;
		return MAP_FAILED;
	}

	return (void *)ret;
}

int munmap(void *addr, size_t length)
{
	/* TODO (done): Implement munmap(). */
	// Elibereaza o regiune de memorie din VAS

	long ret = syscall(__NR_munmap, addr, length);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return 0;
}
