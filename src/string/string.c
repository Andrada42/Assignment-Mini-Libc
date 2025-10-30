// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO (done): Implement strcpy(). */
	//	OBS: const char *source => pointeaza catre char-uri constante (nu pointerul in sine e constant)
	if (source == NULL)
		return NULL;

	char *dest_ptr = destination;
	// Deoarece punem caracter cu caracter la adresa pointata de destination,
	// e nevoie de un pointer temporar,
	// ca sa nu pierdem adresa initiala a sirului de caractere.

	while (*source != '\0') {	// Cat timp primul caracter din sirul la care pointeaza source e != NULL
		*dest_ptr = *source;	// Punem in dest_ptr primul caracter din source
		dest_ptr++;				// dest_ptr va pointa de la urmatorul caracter in colo
		source++;				// source la fel
	}
	*dest_ptr = '\0';	// Punem NULL la final

	return destination;	// Returnam adresa initiala = pointer-ul catre inceputul sirului de caractere
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO (done): Implement strncpy(). */
	if (source == NULL)
		return NULL;

	char *dest_ptr = destination;

	while (*source != '\0' && len > 0) {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
		len--;
	}
	// OBS: Daca strlen(source) >= len, nu se pune '\0' la final in destination
	//		Se pune doar daca strlen(source) < len <=> len > 0
	if (len > 0)
		*dest_ptr = '\0';

	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO (done): Implement strcat(). */
	char *dest_ptr = destination;
	// Parcurgem sirul pana ajungem la final cu pointer-ul dest_ptr
	while (*dest_ptr != '\0') {
		dest_ptr++;
	}

	while (*source != '\0') {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
	}

	*dest_ptr = '\0';
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO (done): Implement strncat(). */
	char *dest_ptr = destination;

	while (*dest_ptr != '\0') {
		dest_ptr++;
	}

	while (*source != '\0' && len > 0) {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
		len--;
	}

	*dest_ptr = '\0';
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO (done): Implement strcmp(). */
	while (*str1 != '\0' && *str2 != '\0') {
		if (*str1 > *str2)
			return 1;
		if (*str1 < *str2)
			return -1;

		str1++;
		str2++;
	}

	if (*str1 != '\0')
		return 1;
	if (*str2 != '\0')
		return -1;
	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO (done): Implement strncmp(). */
	while (*str1 != '\0' && *str2 != '\0' && len > 0) {
		if (*str1 > *str2)
			return 1;
		if (*str1 < *str2)
			return -1;

		str1++;
		str2++;
		len--;
	}

	if (*str1 != '\0' && len > 0)
		return 1;
	if (*str2 != '\0' && len > 0)
		return -1;
	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO (done): Implement strchr(). */
	if (str == NULL)
		return NULL;

	while (*str != c && *str != '\0') {
		str++;
	}
	if(*str == c)
		return (char *)str;		// Functia returneaza un char *, ci nu un const char *
	else						// => Fara castare, putem avea undefined behaviour cand
		return NULL;			// incercam sa modificam datele la care pointeaza
}

char *strrchr(const char *str, int c)
{
	/* TODO (done): Implement strrchr(). */
	if (str == NULL)
		return NULL;

	char *temp = strchr(str, c);
	while(temp != NULL) {
		str = temp;
		temp++;
		temp = strchr(temp, c);
	}
	if(*str == c)
		return (char *)str;
	else
		return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO (done): Implement strstr(). */
	if (needle == NULL || haystack == NULL)
		return (char *)haystack;
	// prima aparitie a lui needle in haystack

	while (*haystack != '\0') {
		const char *haystack_ptr = haystack;
		const char *needle_ptr = needle;
		while (*haystack_ptr == *needle_ptr && *needle_ptr != '\0') {
			haystack_ptr++;
			needle_ptr++;
		}
		if (*needle_ptr == '\0')
			return (char *)haystack;

		haystack++;
	}

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO (done): Implement strrstr(). */
	if (needle == NULL || haystack == NULL)
		return (char *)haystack;
	// ultima aparitie a lui needle in haystack

	const char *temp = strstr(haystack, needle);
	if (temp == NULL)	// Daca nu se gaseste deloc needle in haystack
		return NULL;

	while (temp != NULL) {
		haystack = temp;
		temp++;
		temp = strstr(temp, needle);
	}
	// Daca s-a intrat in while => haystack pointeza catre ultima aparitie
	// a lui needle si aceasta exista cu siguranta
	return (char *)haystack;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO (done): Implement memcpy(). */
	// Deoarece copiem byte cu byte, iar un byte are maxim valoarea 2^8-1 = 255,
	// folosim o castare la tipul unsigned char* pentru cei doi pointeri

	// OBS: nu suporta suprapunere in memorie
	// s = abcdefg
	// dest = s + 2;
	// src = s;
	// num = 3
	// => s = ababafg - pierdem c
	unsigned char *dest_ptr = destination;
	const unsigned char *src_ptr = source;

	for (size_t i = 0; i < num; i++) {
		dest_ptr[i] = src_ptr[i];
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO (done): Implement memmove(). */
	// Exact ca memcpy doar ca suporta suprapunere in memorie
	// s = abcdefg
	// dest = s + 2;
	// src = s;
	// num = 3
	// => s = ababcfg - nu mai pierdem c

	unsigned char *dest_ptr = destination;
	const unsigned char *src_ptr = source;

	if (dest_ptr < src_ptr || dest_ptr >= src_ptr + num) {
		// => putem face copierea bye cu byte de la inceput spre final
		// OBS: in ultimul caz, se poate face si din spre final spre inceput
		for (size_t i = 0; i < num; i++) {
			dest_ptr[i] = src_ptr[i];
		}
	} else {
		// => se face de la final spre inceput, pentru a nu pierde date
		// OBS: size_t e unsigned => cand i = 0 si se face i-- trebuie sa nu se faca underflow
		//		facem asa incat i sa se opreasca atunci cand e 0
		for (size_t i = num; i > 0; i--) {
			dest_ptr[i - 1] = src_ptr[i - 1];
		}
	}

	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO (done): Implement memcmp(). */
	// Comparam byte cu byte
	unsigned char *str1 = (unsigned char *)ptr1;
	unsigned char *str2 = (unsigned char *)ptr2;

	while (num > 0) {
		if (*str1 > *str2)
			return 1;
		if (*str1 < *str2)
			return -1;

		str1++;
		str2++;
		num--;
	}

	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO (done): Implement memset(). */
	if (source == NULL)
		return NULL;

	unsigned char *src_ptr = source;

	for (size_t i = 0; i < num; i++) {
		src_ptr[i] = (unsigned char)value;
	}

	return source;
}
