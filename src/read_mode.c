/*
    This modules answers the -r or --read mode by opening and displaying a textual file passed by argument. 

    Developped by Gioele Carlani.
    Last update 4 November 2026 (version 0.0.0).
*/
#include "safe_close/garbage.h"
#include "safe_close/safe_close.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

void read_mode(setting_t setting, char* filename){ // Answer to the -r or --read option by displaying the provided file.
    char* buffers[2] = {NULL, NULL}; // I'll use to buffers to avoid to overwrite parts of the file
    buffers[0] = s_malloc((size_t)(settings.buff_size*sizeof(char))); // Char size is usually 1 byte but is better to use sizeof(...)
    buffers[1] = s_malloc((size_t)(settings.buff_size*sizeof(char)));
    int offset = 0;

    int fd = open(filename, O_RDONLY);
    int err = pread()
}