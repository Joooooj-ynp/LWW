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


void read_mode(const setting_t settings, int argc, char** argv, int i){                        // Answer to the -r or --read option by displaying the provided file.
    char* filename = argv[++i]; // The next parameter should be the text filename
    if (filename == NULL){  // argc ends with a NULL pointer
        user_error_exit("READ MODE\0", NOFILENAME, -1);
    }

    int fd = open(filename, O_RDONLY);
    if (fd == -1){
        system_error_exit("read_mode (while opening the given file)\0", -1); // The file has not been opened yet
    }

    ssize_t n_char = 0;
    line_t* head = c_line_t(settings, fd);
    line_t* curr_line = head;
    for (int j=0; j < settings.n_lines; j++){
        int n_char = read_chunk(settings.line_size, fd, curr_line->line);
        if (n_char == -1){
            system_error_exit("in read_mode (while reading the given file)\0", fd);
        }
        curr_line->length = n_char;
        curr_line->chunk = j;
        if (n_char == 0){ // End of the file
            curr_line->next = NULL;
            break;
        }

        curr_line->next = c_line_t(settings, fd);
        curr_line = curr_line->next;
    }

    curr_line = head;
    int j=0;
    while (curr_line!=NULL){
        fprintf(stdout, "line %d:       %s  %d\n", j++, curr_line->line, curr_line->length);
        curr_line = curr_line->next;
    }

    if (close(fd) == -1){
        system_error_exit("in read_mode (while trying to close the given file)\0", -1);
    }
}

ssize_t read_chunk(const int line_size, const int fd, char buffer[]){                          // Read the file given as a parameter and cut it at the last space or put a "-" in the last character 
                                                                                               // if the word is bigger than the buffersize
    off_t offset = 0;
    ssize_t n_char = 0;
    n_char = read(fd, buffer, (line_size + 1));
    ssize_t char_read = 0;

    ssize_t index = 0;
    int last_space = 0;
    for (index; index < n_char; index++){
        if (buffer[(int)(index)] == ' '){
            last_space = index;          // The index of the last space
        } else if (buffer[(int)(index)] == '\n'){
            buffer[(int)(index)] = '\0'; // The first '\n becomes the end of line
            break;
        }
    }

    if (index == n_char){ // Case with no \n
        index--;
        if (last_space == 0) {
            buffer[(int)(index-1)] = '-';
            buffer[(int)(index)] = '\0';
            index = index - 2;
            char_read = index + 1; 
        } else {
            buffer[(int)(last_space)] = '\0';
            index = last_space;
            char_read = index; // I don't count the space
        }
    } else {
        char_read = index - 1;  // I don't coun't the new_line (the index is always one bigger than the end)
    }

    offset = (off_t)(index - n_char + 1);
    lseek(fd, offset, SEEK_CUR);

    return char_read;
}

line_t* c_line_t(const setting_t settings, const int fd){                                       // Allows to create a line_t node of the linked list.
    line_t* line = (line_t*)s_malloc(sizeof(line_t), fd); // Technically line_t holds is 24 bytes
    line->line = (char*)s_calloc((size_t)(settings.line_size+1), sizeof(char), fd); // The last space is for the \0 character
    line->line[settings.line_size] = '\0';
    line->next = NULL;
    line->length = 0;
    line->chunk = 0;
    return line;
}