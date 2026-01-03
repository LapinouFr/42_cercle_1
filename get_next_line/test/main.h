#ifndef DEBUG
#define DEBUG 0
#endif

#include<stdio.h>
#include<string.h>

#if DEBUG == 1
#define debug(...) __builtin_printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <stdio.h>
#include <string.h>
#include <ctype.h>


void debug2(size_t longueur, const char *chainecorps, const char *chainearg) {
    if (!chainecorps) {
        return;
    }

    char output_buffer[longueur + 1];

    if (!chainearg) {
        memset(output_buffer, '?', longueur);
    } else {
        for (size_t i = 0; i < longueur; i++) {
            if (chainearg[i] == '\0') {
                output_buffer[i] = '?'; 
			} else if (chainearg[i] == '\n') {
				output_buffer[i] = '~';
            } else if (isprint((unsigned char)chainearg[i])) {
                output_buffer[i] = chainearg[i];
            } else {
                output_buffer[i] = '?';
            }
        }
    }

    output_buffer[longueur] = '\0';
    __builtin_printf(chainecorps, output_buffer);
}
