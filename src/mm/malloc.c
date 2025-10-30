// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>	// Pentru eroarea data de reallocarray la overflow

typedef struct malloc_info {
	size_t size;	// dimensiunea alocata in bytes
} malloc_info;

void *malloc(size_t size)
{
	/* TODO (done): Implement malloc(). */
	// OBS: malloc(0) => NULL
	// OBS: Checker-ul indica sa folosim mmap() din sys/mman.h
	// OBS: Pentru free <=> munmap, e necesar sa stim cati bytes trebuie eliberati
	//		=> retinem numarul de bytes pe care ii alocam acum intr-un camp dintr-o
	//		structura pe care o definim (malloc_info)
	//		Alocam cu mmap memorie pentru ea + size (parametrul) bytes
	//		=> imediat dupa adresa structurii se afla size bytes rezervati
	//		Returnam un pointer catre inceputul celor size bytes
	//		Astfel putem avea acces la dimensiunea variabilei pentru care alocam
	//		memorie (stim ca dimensiunea e in structul situat imediat inainte de ea)

	if (size == 0)
		return NULL;
	malloc_info *mi = mmap(NULL, size + sizeof(malloc_info),
								PROT_READ | PROT_WRITE,
								MAP_PRIVATE | MAP_ANONYMOUS,
								-1, 0);
	// Cand adresa nu e specificata (NULL), cauta kernel-ul una disponibila.
	// prot = PROT_READ | PROT_WRITE => permisiuni de read si write
	// flags = MAP_PRIVATE | MAP_ANONYMOUS
	// 		MAP_PRIVATE		=> 	memorie izolata a procesului (modificarie din VAS
	//						 	nu modifica fisierul la care e mapata memoria)
	//		MAP_ANONYMOUS	=> 	nu foloseste un fisier
	// 		OBS: logic, daca nu folosim un fisier nu ar fi nevoie si de MAP_PRIVATE
	//			 dar asa e mai safe pentru orice kernel
	// fd = -1 => nu se mapeaza un fisier
	// offset = o

	if (mi == MAP_FAILED)
		return NULL;

	mi->size = size;

	void *ptr = (void *)(mi + 1);  // Adresa imediat dupa structul mi (de unde incep cei size bytes)
	return ptr;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO (done): Implement calloc(). */
	if (size == 0)
		return NULL;

	malloc_info *mi = mmap(NULL, nmemb * size + sizeof(malloc_info),
								PROT_READ | PROT_WRITE,
								MAP_PRIVATE | MAP_ANONYMOUS,
								-1, 0);
	if (mi == MAP_FAILED)
		return NULL;

	mi->size = nmemb * size;

	void *ptr = (void *)(mi + 1);
	ptr = memset(ptr, 0, size);	// Incarcam cu 0 fiecare byte
	return ptr;
}

void free(void *ptr)
{
	/* TODO (done): Implement free(). */
	if (ptr == NULL)
		return;

	malloc_info *mi = (malloc_info *)ptr - 1;
	// OBS: ptr trebuie castat mai intai ca sa putem face - 1

	munmap(mi, mi->size + sizeof(malloc_info));	// Dealocam si malloc_info
}

void *realloc(void *ptr, size_t size)
{
	/* TODO (done): Implement realloc(). */
	if (size == 0)
		return NULL;

	malloc_info *mi = (malloc_info *)ptr - 1;
	malloc_info *mi_new = mremap(mi, mi->size + sizeof(malloc_info), size + sizeof(malloc_info), MREMAP_MAYMOVE);
	// flags = MREMAP_MAYMOVE => daca nu e suficient spatiu disponibil
	//							 unde se afla, se poate muta regiunea de memorie
	if ((void *)mi_new == MAP_FAILED)
		return NULL;

	mi_new->size = size;
	void *ptr_new = (void *)(mi_new + 1);
	return ptr_new;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO (done): Implement reallocarray(). */
	// Realloc dar specifica nr. de elemente (nmemb) si nr. de bytes al unui element (size)
	// Trateaza cu eroarea ENOMEM () cazurile in care
	// 		size = 0
	// 		nmemb * size > dimensiunea lui size_t (care e transmis la realloc)
	// __SIZE_MAX__ = valoarea maxima a lui size_t (dar e un macro al compilatorului)

	if (size == 0 || nmemb > __SIZE_MAX__/size) {
		errno = ENOMEM;
		return NULL;
	}

	return realloc(ptr, nmemb * size);
}
