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
    char* buffers[2] = {NULL, NULL}; // I'll use to buffers to avoid to overwrite parts of the file
    int buff_size[2] = {0, 0};
    char* filename = argv[++i]; // The next parameter should be the text filename
    if (filename == NULL){  // argc ends with a NULL pointer
        user_error_exit("READ MODE\0", NOFILENAME, -1);
    }
    ssize_t n_char = 0;
    line_t* head = NULL;

    int fd = open(filename, O_RDONLY);
    if (fd == -1){
        system_error_exit("read_mode (while opening the given file)\0", -1); // The file has not been opened yet
    }

    for (int j=0; j<2; j++){ // Setting up the two buffers
        buffers[j] = (char* )s_calloc((size_t)(settings.buff_size + 1), sizeof(char), fd); // Char size is usually 1 byte but is better to use sizeof(...). The last
                                                                                           // character is '\0'.
        n_char = read_chunk(settings.buff_size, fd, buffers[j]);
        if (n_char == -1){
            system_error_exit("read_mode (while reading the given file)\0", fd);
        }
        buff_size[j] = n_char;
    }

    head = format(settings, buffers[0], buff_size[0], fd);
    line_t* curr = head;
    int j=0;
    fprintf(stdout, "size of the chunk: %d %s\n\n\n", buff_size[0], buffers[0]);
    while (curr!=NULL){
        fprintf(stdout, "line %d:       %s  %d\n", j++, curr->line, curr->length);
        curr = curr->next;
    }

    if (close(fd) == -1){
        system_error_exit("in read_mode (while trying to close the given file)\0", -1);
    }
}

ssize_t read_chunk(const int buff_size, const int fd, char buffer[]){                          // Read the file given as a parameter and cut it at the last space or put a "-" in the last character 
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

    index = (index>0)? (index) : (n_char - 1);
    offset = (off_t)(index - n_char + 1);
    lseek(fd, offset, SEEK_CUR);

    return (index + 1);
}

line_t* format(const setting_t settings, char buffer[], int buff_size, const int fd){          // Allows to divide the buffer in lines of the specified dimension (setting.line_size). Creates a 
                                                                                               // linked list of the consecutive lines.
    line_t* head_line = c_line_t(settings, fd);
    line_t* curr_line = head_line; // Attention at the duplicated pointer (could create problems like ude after free)
    int curr_pos = 0;
    int line_start = 0;
    int last_space = 0;

    while(curr_pos < buff_size){
        if (buffer[curr_pos] == ' ' || buffer[curr_pos] == '\0'){ // I find the last space in the line.
            last_space = curr_pos;
        }

        if ((curr_pos - line_start) == settings.line_size){ // Repeated code may cause errors (NEEEDS RESTYLING LATERS)
            char* start = (char*)(buffer + line_start*sizeof(char)); 
            int size = last_space - line_start;
            if (size == 0){
                size = settings.line_size - 1;
                line_start += size;
                last_space += size;
                curr_line->line[size] = '-';
                curr_line->line[size+1] = '\0';
            } else {
                line_start = ++last_space;
                curr_pos = line_start;
                curr_line->line[size] = '\0';
            }        
            memcpy(curr_line->line, start, size);
            curr_line->length = size;
            curr_line->chunk = 0;
            curr_line->next = c_line_t(settings, fd);
            curr_line = curr_line->next;
        } else if (buffer[curr_pos] == '\n') {
            last_space = curr_pos;
            char* start = (char*)(buffer + line_start*sizeof(char)); 
            int size = curr_pos - line_start;
            line_start = ++curr_pos;
            last_space = curr_pos;
            curr_line->line[curr_pos] = '\0';      
            memcpy(curr_line->line, start, size);
            curr_line->length = size;
            curr_line->chunk = 0;
            curr_line->next = c_line_t(settings, fd);
            curr_line = curr_line->next;
        } else {
            curr_pos++;
            continue;
        }
    }

    // Last block
    char* start = (char*)(buffer + line_start*sizeof(char)); 
    int size = buff_size - line_start;
    printf("%d %d %d \n", buff_size, line_start, size);

    curr_line->line[size] = '\0';        
    memcpy(curr_line->line, start, size);
    curr_line->length = size;
    curr_line->chunk = 1; // Tells that is the last block of the chunk
    curr_line->next = NULL;

    return head_line;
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