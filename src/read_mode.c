/*
    This modules answers the -r or --read mode by opening and displaying a textual file passed by argument. 

    Developped by Gioele Carlani.
    Last update 8 November 2026 (version 0.0.0).
*/
#include "read_mode.h"
#include "safe_close/garbage.h"
#include "safe_close/safe_close.h"
#include "setting.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>


void read_mode(const setting_t settings, int argc, char** argv, int i){        // Answer to the -r or --read option by displaying the provided file.
    char* buffers[2] = {NULL, NULL}; // I'll use to buffers to avoid to overwrite parts of the file
    char* filename = argv[++i]; // The next parameter should be the text filename
    ssize_t n_char = 0;

    int fd = open(filename, O_RDONLY);
    if (fd == -1){
        system_error_exit("read_mode (while opening the given file)\0", -1); // The file has not been opened yet
    }

    for (int i=0; i<2; i++){ // Setting up the two buffers
        buffers[i] = (char* )s_calloc((size_t)(settings.buff_size*sizeof(char)) + 1, fd); // Char size is usually 1 byte but is better to use sizeof(...). The last character 
                                                                                          // is '\0'.
        n_char = read_chunk(settings.buff_size, fd, buffers[i]);
        if (n_char == -1){
            system_error_exit("read_mode (while reading the given file)\0", fd);
        }
    }


}

ssize_t read_chunk(const int buff_size, const int fd, char buffer[]){          // Read the file given as a parameter and cut it at the last space or put a "-" in the last character 
                                                                               // if the word is bigger than the buffersize
    off_t offset = 0;
    ssize_t n_char = 0;
    n_char = read(fd, buffer, buff_size);
    buffer[(int)(n_char)] = '\0';

    ssize_t index = (n_char) - 1;
    for (; index>0; index--){
        if (buffer[(int)(index)] == ' '){
            buffer[(int)(index)] = '\0'; // The last space becomes the end of the string
            break;
        }
    }

    if (index == 0){
        buffer[(int)(n_char -1)] = '-';
        index = n_char - 1; 
    }

    offset = (off_t)(index - n_char + 1);
    lseek(fd, offset, SEEK_CUR);

    return (index + 1);
}

line_t* format(const setting_t settings, char buffer, const int fd){            // Allows to divide the buffer in lines of the specified dimension (setting.line_size). Creates a 
                                                                                // linked list of the consecutive lines.
    line_t* head_line = (line_t*)s_malloc(sizeof(line_t), fd); // Technically line_t holds is 24 bytes
    head_line->line = (char*)s_calloc(settings.line_size*sizeof(char), fd);
}