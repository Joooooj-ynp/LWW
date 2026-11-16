/*
    Light-Weight Writer (LWW)

    This program aims to be a really simple but powerfull and hopefully light-weight alternative to nano or vim.

    Developped by Gioele Carlani.
    Last update 15 November 2026 (version 0.0.0).
*/
#include "safe_close/garbage.h"
#include "safe_close/safe_close.h"
#include "help.h"
#include "setting.h"
#include "read_mode.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

ssize_t line_gets(char* buffer, int size, int fd);


int main(int argc, char* argv[]){
    #ifdef DEBUG
    fprintf(stdout, "[MAIN] Initialising the Light-Weight Writer (LWW) program\n");
    fprintf(stdout, "[MAIN] Opening the config file\n\n");
    #endif

    setting_t settings = {0, 0, 0};
    int err = 0;
    int config = open("config/config.txt", O_RDONLY);

    if (config == -1) {
        if (errno != ENOENT) system_error_exit("main (while opening the config file)\0", -1);

        // If the file does not exist I'll try to create it with (0, 0, 0) and open it again
        write_config(settings);
        config = open("config/config.txt", O_RDONLY);
        if (config == -1 ) system_error_exit("main (while opening the config file)\0", -1); // Reopen maybe create an error
    }
    char buffer[100] = "\0";

    ssize_t n_char = line_gets(buffer, sizeof(buffer), config);
    if (n_char == -1){
        system_error_exit("main (while reading the config file)\0", config);
    }

    while (n_char != 0){
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (buffer == '\0') continue; // skips the empty lines

        char* attr = strtok(buffer, " ");
        char* value = strtok(NULL, " ");
        if (attr == NULL || value == NULL){
            user_error_exit("MAIN\0", CONFIG_ERROR, config);
        }

        if (strcmp(attr, "LINES")==0){
            char* ptr = strrchr(value, '\n');
            if (ptr!=NULL){
                *ptr = '\0';
            }
            if (!is_number(value)){
                user_error_exit("MAIN\0", CONFIG_ERROR, config);
            }
            errno = 0;
            settings.n_lines = (int)strtol(value, NULL, 10);
            if (settings.n_lines < 0) user_error_exit("MAIN\0", CONFIG_ERROR, config);
            if (errno != 0) system_error_exit("main (while reading the config file)\0", config);
        } else if (strcmp(attr, "INLINE")==0){
            if (strcmp(value, "0")==0){
                settings.inl = 0;
            } else if (strcmp(value, "1")==0){
                settings.inl = 1;
            } else {
                user_error_exit("MAIN\0", CONFIG_ERROR, config);
            }
        } else if (strcmp(attr, "LINESIZE")==0){
            char* ptr = strrchr(value, '\n');
            if (ptr!=NULL){
                *ptr = '\0';
            }
            if (!is_number(value)){
                user_error_exit("MAIN\0", CONFIG_ERROR, config);
            }
            errno = 0;
            settings.line_size = (int)strtol(value, NULL, 10);
            if (settings.line_size < 2 && settings.line_size != 0) user_error_exit("MAIN\0", CONFIG_ERROR, config);
            if (errno != 0) system_error_exit("main (while reading the config file)\0", config);
        } else {
            user_error_exit("MAIN\0", CONFIG_ERROR, config);
        }

        n_char = line_gets(buffer, sizeof(buffer), config);
        if (n_char == -1){
            system_error_exit("main (while reading the config file)\0", config);
        }
    }
    err = close(config);
    if (err == -1){
        system_error_exit("main (while closing the config file)\0", -1); // Closing the file already gave an error
    }


    if (argc == 1){
        user_error_exit("MAIN\0", NO_ARGUMENT, -1);
    } else if (strcmp(argv[1], "--help")==0 || strcmp(argv[1], "-h")==0){
        help();
        s_exit(SCODE, -1);
    }

    for (int i=1; i<argc; i++){ // The first argument passed is the program name
        if (strcmp(argv[i], "--setting")==0 || strcmp(argv[i], "-s")==0){
            i = setting(argc, argv, ++i, &settings) - 1;
        } else if (strcmp(argv[i], "--read")==0 || strcmp(argv[i], "-r")==0){
            read_mode(settings, argc, argv, i);
            i++; // Skip the filename  
        } else {
            user_error_exit("MAIN\0", UKNOWN_COMMAND, -1);
        }
    }

    #ifdef DEBUG
    fprintf(stdout, "[MAIN] Closing the program\n");
    #endif
    s_exit(SCODE, -1);
} 


ssize_t line_gets(char* buffer, int size, int fd){
    for (int i=0; i<size; i++) buffer[i] = 0;
    ssize_t n_read = read(fd, buffer, (size-1)); // Read does not add the /0 value
    buffer[(size-1)] = '\0'; 
    off_t offset = 0;

    ssize_t ind = n_read - 1; // Last valid index read
    for (ssize_t i = ind; i>0; i--){ 
        if (buffer[(int)(i)] == '\n'){ // I search the last \n value.
            buffer[(int)(i)] = '\0';
            ind = i; 
        }
    }

    offset = (off_t)(ind - n_read + 1);
    lseek(fd, offset, SEEK_CUR);
    return (ind + 1);
}