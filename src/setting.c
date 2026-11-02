/*
    This module answer to the -s or --setting option. It reads the value passed from the command line and saves them in the confing file.

    Developped by Gioele Carlani.
    Last update 2 November 2026 (version 0.0.0).
*/

#include "setting.h"
#include "safe_close/safe_close.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

int setting(int argc, char** argv, int i, int* buff_size, int* inl, int* line_size){ // Answer the -s or --settings option. Sets the file passed after in the config 
                                                                                     // file without manually modifing it. 
    for (; i<argc; i+=2){
        if (argv[i][0] == '-') break; // Another option was found
        else if (strcmp(argv[i], "BUFFERSIZE") == 0){
            if (!is_number(argv[i+1])){
                user_error_exit("settings", WRONG_BUFF_SIZE);
            }
            (*buff_size) = atoi(argv[i+1]);
        } else if (strcmp(argv[i], "INLINE") == 0){
            if (strcmp(argv[i+1], "True")==0){
                (*inl) = 1;
            } else if (strcmp(argv[i+1], "False")==0){
                (*inl) = 0;
            } else {
                user_error_exit("settings", WRONG_INLINE);
            }
        } else if (strcmp(argv[i], "LINESIZE") == 0){
            if (!is_number(argv[i+1])){
                user_error_exit("Settings", WRONG_LINE_SIZE);
            }
            (*line_size) = atoi(argv[i+1]);
        } else {
            user_error_exit("settings", WRONG_ATTR);
        }
    }

    FILE* config = fopen("config/config.txt", "w");
    if (!config){
        system_error_exit("setting (while opening the config file)\0");
    }
    fprintf(config, "BUFFERSIZE %d\nINLINE %d\nLINESIZE %d\n", (*buff_size), (*inl), (*line_size));
    fprintf(stdout, "modified value: \n     BUFFERSIZE %d\n     INLINE %d\n     LINESIZE %d\n", (*buff_size), (*inl), (*line_size));
    fclose(config);
    return i;
}

int is_number(const char* s){                                                        // Checks whether a string contains only digits.
    if (*s == '\0') return 0;
    for (; *s; s++){
        if (!isdigit((unsigned char)*s)) return 0;
    }
    return 1;
}