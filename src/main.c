/*
    Light-Weight Writer (LWW)

    This program aims to be a really simple but powerfull and hopefully light-weight alternative to nano or vim.

    Developped by Gioele Carlani.
    Last update 2 November 2026 (version 0.0.0).
*/
#include "safe_close/garbage.h"
#include "safe_close/safe_close.h"
#include "help.h"
#include "setting.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


int main(int argc, char* argv[]){
    #ifdef DEBUG
    fprintf(stdout, "[MAIN] Initialising the Light-Weight Writer (LWW) program\n");
    fprintf(stdout, "[MAIN] Opening the config file\n");
    #endif

    int buff_size = 0;
    int inl = -1;
    int line_size = 0;


    FILE* config = fopen("config/config.txt", "r");
    if (!config) {
        system_error_exit("main (while opening the config file)\0");
    }
    char buffer[100] = "\0";
    while (fgets(buffer, sizeof(buffer), config) != NULL){
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (buffer == '\0') continue; // skips the empty lines

        char* attr = strtok(buffer, " ");
        char* value = strtok(NULL, " ");
        if (attr == NULL || value == NULL){
            fclose(config);
            user_error_exit("MAIN\0", CONFIG_ERROR);
        }

        if (strcmp(attr, "BUFFERSIZE")==0){
            char* ptr = strrchr(value, '\n');
            if (ptr!=NULL){
                *ptr = '\0';
            }
            if (!is_number(value)){
                fclose(config);
                user_error_exit("MAIN\0", CONFIG_ERROR);
            }
            buff_size = atoi(value);
        } else if (strcmp(attr, "INLINE")==0){
            if (strcmp(value, "0")==0){
                inl = 1;
            } else if (strcmp(value, "1")==0){
                inl = 0;
            } else {
                fclose(config);
                user_error_exit("MAIN\0", CONFIG_ERROR);
            }
        } else if (strcmp(attr, "LINESIZE")==0){
            char* ptr = strrchr(value, '\n');
            if (ptr!=NULL){
                *ptr = '\0';
            }
            if (!is_number(value)){
                fclose(config);
                user_error_exit("MAIN\0", CONFIG_ERROR);
            }
            line_size = atoi(value);
        } else {
            fclose(config);
            user_error_exit("MAIN\0", CONFIG_ERROR);
        }
    }
    fclose(config);


    if (argc == 1){
        user_error_exit("MAIN\0", NO_ARGUMENT);
    } 
    for (int i=1; i<argc; i++){ // The first argument passed is the program name
        if (strcmp(argv[i], "--help")==0 || strcmp(argv[i], "-h")==0){
            help();
            s_exit(SCODE);
        } else if (strcmp(argv[i], "--setting")==0 || strcmp(argv[i], "-s")==0){
            i = setting(argc, argv, ++i, &buff_size, &inl, &line_size) - 1;
        } else {
            user_error_exit("MAIN\0", UKNOWN_COMMAND);
        }
    }

    #ifdef DEBUG
    fprintf(stdout, "[MAIN] Closing the program\n");
    #endif
    s_exit(SCODE);
} 