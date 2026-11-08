/*
    This module answer to the -s or --setting option. It reads the value passed from the command line and saves them in the confing file.

    Developped by Gioele Carlani.
    Last update 6 November 2026 (version 0.0.0).
*/

#include "setting.h"
#include "safe_close/safe_close.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int setting(int argc, char** argv, int i, setting_t* settings){ // Answer the -s or --settings option. Sets the file passed after in the config 
                                                                // file without manually modifing it. 
    int err = 0;
    for (; i<argc; i+=2){
        if (argv[i][0] == '-') break; // Another option was found
        else if (strcmp(argv[i], "BUFFERSIZE") == 0){
            if (!is_number(argv[i+1])){
                user_error_exit("settings", WRONG_BUFF_SIZE, -1);
            }
            settings->buff_size = atoi(argv[i+1]);
        } else if (strcmp(argv[i], "INLINE") == 0){
            if (strcmp(argv[i+1], "True")==0){
                settings->inl = 1;
            } else if (strcmp(argv[i+1], "False")==0){
                settings->inl = 0;
            } else {
                user_error_exit("settings", WRONG_INLINE, -1);
            }
        } else if (strcmp(argv[i], "LINESIZE") == 0){
            if (!is_number(argv[i+1])){
                user_error_exit("Settings", WRONG_LINE_SIZE, -1);
            }
            settings->line_size = atoi(argv[i+1]);
        } else {
            user_error_exit("settings", WRONG_ATTR, -1);
        }
    }

    int config = open("config/config.txt", O_WRONLY);
    if (config == -1){
        system_error_exit("setting (while opening the config file)\0", -1); // The file didn't open
    }

    err = dprintf(config, "BUFFERSIZE %d\nINLINE %d\nLINESIZE %d\n", settings->buff_size, settings->inl, settings->line_size); // It returns an int not a ssize_t
    if (err == -1){
        system_error_exit("settings (while writing the config file)\0", config);
    }
    fprintf(stdout, "modified value: \n     BUFFERSIZE %d\n     INLINE %d\n     LINESIZE %d\n", settings->buff_size, settings->inl, settings->line_size);
    err = close(config);
    if (err == -1){
        system_error_exit("settings (while closing the config file)\0", -1); // The file already failed to open
    }
    return i;
}

int is_number(const char* s){                                   // Checks whether a string contains only digits.
    if (*s == '\0') return 0;
    for (; *s; s++){
        if (!isdigit((unsigned char)*s)) return 0;
    }
    return 1;
}