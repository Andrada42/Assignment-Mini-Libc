#include <stdio.h>
#include <string.h>         // Pentru strlen()
#include <internal/io.h>    // Pentru write()
#include <errno.h>          // Pentru a seta errno

int puts(const char *str) {
    // Se garanteaza ca str are NULL la final
    // OBS: EOF nu apare in errno.h => doar returnam -1 in acest caz
    size_t len = strlen(str);

    if (write(1, str, len) < 0)
        return -1;  // EOF
    if (write(1, "\n", 1) < 0)
        return -1;  // EOF
    
    return len +1;  // Succes => orice valoare >= 0 (in acest caz nr. de caractere scrise)
}