/*
    This module answer to the -s or --setting option. It reads the value passed from the command line and saves them in the confing file.

    Developped by Gioele Carlani.
    Last update 15 November 2026 (version 0.0.0).
*/

#include "setting.h"
#include "safe_close/safe_close.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int setting(int argc, char** argv, int i, setting_t* settings){ // Answer the -s or --settings option. Sets the file passed after in the config 
                                                                // file without manually modifing it. 
    int err = 0;
    for (; i<argc; i+=2){
        if (argv[i][0] == '-') break; // Another option was found
        else if (strcmp(argv[i], "LINES") == 0){
            if (!is_number(argv[i+1])){
                user_error_exit("SETTINGS", WRONG_N_LINES_T, -1);
            }
            errno = 0;
            settings->n_lines = (int)strtol(argv[i+1], NULL, 10);
            if (settings->n_lines < 0) user_error_exit("SETTINGS\0", WRONG_N_LINES, -1);
            if (errno != 0) system_error_exit("settings (while reading the input)\0", -1);
        } else if (strcmp(argv[i], "INLINE") == 0){
            if (strcmp(argv[i+1], "True")==0){
                settings->inl = 1;
            } else if (strcmp(argv[i+1], "False")==0){
                settings->inl = 0;
            } else {
                user_error_exit("SETTINGS\0", WRONG_INLINE_T, -1);
            }
        } else if (strcmp(argv[i], "LINESIZE") == 0){
            if (!is_number(argv[i+1])){
                user_error_exit("SETTINGS", WRONG_LINE_SIZE_T, -1);
            }
            errno = 0;
            settings->line_size = strtol(argv[i+1], NULL, 10);
            if (settings->line_size < 2 && settings->line_size != 0) user_error_exit("SETTINGS\0", WRONG_LINE_SIZE, -1);
            if (errno != 0) system_error_exit("settings (while reading the input)\0", -1);
        } else {
            user_error_exit("SETTINGS\0", WRONG_ATTR, -1);
        }
    }

    write_config(*settings);
    fprintf(stdout, "modified value: \n     LINES %d\n     INLINE %d\n     LINESIZE %d\n", settings->n_lines, settings->inl, settings->line_size);
    
    return i;
}

int is_number(const char* s){                                   // Checks whether a string contains only digits.
    if (*s == '\0') return 0;
    for (; *s; s++){
        if (!isdigit((unsigned char)*s)) return 0;
    }
    return 1;
}

int write_config(const setting_t settings){                     // Write in the config file the given values in settings.
    int err = 0;
    mode_t mode = (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH); // Permission bit set to 666 (other should be able to modify and read the file)
    int config = open("config/config.txt", O_WRONLY | O_CREAT | O_TRUNC, mode);
    if (config == -1){
        system_error_exit("setting (while opening the config file)\0", -1); // The file didn't open
    }

    err = dprintf(config, "LINES %d\nINLINE %d\nLINESIZE %d\n", settings.n_lines, settings.inl, settings.line_size); // It returns an int not a ssize_t
    if (err == -1){
        system_error_exit("settings (while writing the config file)\0", config);
    }
    
    err = close(config);
    if (err == -1){
        system_error_exit("settings (while closing the config file)\0", -1); // The file already failed to open
    }
}