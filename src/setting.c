/*
    This module answer to the -s or --setting option. It reads the value passed from the command line and saves them in the confing file.

    Developped by Gioele Carlani.
    Last update 29 November 2026 (version 0.0.0).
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
        else read_value(argv[i], (argv[i+1])? argv[i+1] : "0", settings, "SETTINGS\0", -1);
    }

    write_config(*settings);
    fprintf(stdout, "modified values: \n"
                    "       LINES %d\n"     
                    "       INLINE %d\n"    
                    "       LINESIZE %d\n"   
                    "       WRITEBUFFER %d\n", 
                    settings->n_lines, settings->inl, settings->line_size, settings->wbuffer);
    
    return i;
}

int is_number(const char* s){                                   // Checks whether a string contains only digits.
    if (s == NULL) return 0;
    if (*s == '\0') return 0;
    for (; *s; s++){
        if (!isdigit((unsigned char)*s)) return 0;
    }
    return 1;
}

void write_config(const setting_t settings){                     // Write in the config file the given values in settings.
    int err = 0;
    mode_t mode = (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH); // Permission bit set to 666 (other should be able to modify and read the file)
    int config = open("config/config.txt", O_WRONLY | O_CREAT | O_TRUNC, mode);
    if (config == -1){
        system_error_exit("setting (while opening the config file)\0", -1); // The file didn't open
    }

    err = dprintf(config, "LINES %d\n"
                          "INLINE %d\n"
                          "LINESIZE %d\n"
                          "WRITEBUFFER %d\n", 
                        settings.n_lines, settings.inl, settings.line_size, settings.wbuffer); // It returns an int not a ssize_t
    if (err == -1){
        system_error_exit("settings (while writing the config file)\0", config);
    }
    
    err = close(config);
    if (err == -1){
        system_error_exit("settings (while closing the config file)\0", -1); // The file already failed to open
    }
}

void read_value(const char* attr, const char* value, setting_t* settings, const char* func, int fd){ // Reads a saves a value from cmd line or config file
    if (strcmp(attr, "LINES") == 0){
        if (!is_number(value)){
            user_error_exit(func, (strcmp(func, "MAIN\0") == 0)? CONFIG_ERROR : WRONG_N_LINES_T, fd);
        }
        errno = 0;
        settings->n_lines = (int)strtol(value, NULL, 10);
        if (errno != 0) system_error_exit((strcmp(func, "MAIN\0") == 0)? "main (while reading the config file)\0" :"settings (while reading the input)\0", fd);
        if (settings->n_lines < 0) user_error_exit(func, (strcmp(func, "MAIN\0") == 0)? CONFIG_ERROR : WRONG_N_LINES_T, fd);
    } else if (strcmp(attr, "INLINE") == 0){
        if (strcmp(value, "True") ==0 || strcmp(value, "1") == 0){
            settings->inl = 1;
        } else if (strcmp(value, "False") == 0 || strcmp(value, "0") == 0){
            settings->inl = 0;
        } else {
            user_error_exit(func, (strcmp(func, "MAIN\0") == 0)? CONFIG_ERROR : WRONG_INLINE_T, fd);
        }
    } else if (strcmp(attr, "LINESIZE") == 0){
        if (!is_number(value)){
            user_error_exit(func, (strcmp(func, "MAIN\0") == 0)? CONFIG_ERROR : WRONG_LINE_SIZE_T, fd);
        }
        errno = 0;
        settings->line_size = strtol(value, NULL, 10);
        if (errno != 0) system_error_exit((strcmp(func, "MAIN\0") == 0)? "main (while reading the config file)\0" :"settings (while reading the input)\0", fd);
        if (settings->line_size < 2 && settings->line_size != 0) user_error_exit(func, (strcmp(func, "MAIN\0")==0)? CONFIG_ERROR : WRONG_LINE_SIZE_T, fd);
    } else if (strcmp(attr, "WRITEBUFFER") == 0){
        if (!is_number(value)){
            user_error_exit(func, (strcmp(func, "MAIN\0") == 0)? CONFIG_ERROR : WRONG_WRITE_BUFFER_T, fd);
        }
        errno = 0;
        settings->wbuffer = strtol(value, NULL, 10);
        if (errno != 0) system_error_exit((strcmp(func, "MAIN\0") == 0)? "main (while reading the config file)\0" :"settings (while reading the input)\0", fd);
        if ((settings->wbuffer > (settings->n_lines*settings->line_size)) && settings->wbuffer!=0) user_error_exit(func, (strcmp(func, "MAIN\0")==0)? CONFIG_ERROR : WRONG_WRITE_BUFFER_T, fd);
    } else {
        user_error_exit(func, (strcmp(func, "MAIN\0") == 0)? CONFIG_ERROR : WRONG_ATTR, fd);
    }
}