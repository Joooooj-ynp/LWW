/*
    Safe Exit Module

    This module has been created to safely exit a program handling booth the errors that maya rose during execution and freeing the the allocated memory during 
    execution. 
    The convention used by this program is to exit the code with 0 or a non-negative number in case of no errors and -1 in case of errors. 
    The errors array should be updated with the standard message for each error in the program.

    Developped by Gioele Carlani.
    Last update 29 November 2026 (version 0.0.2).
*/

#include "safe_close.h"
#include "garbage.h"
#include "../read_mode.h"
#include <stdio.h>
#include <sys/types.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

const char* errors[]={
/*0*/     "TEST ERROR: Not a real error but just a debug feature.\0",
/*1*/     "UKNOWN COMMAND: This command is not defined. Try checking --help.\0",
/*2*/     "ERROR: No argument was passed to the program. Try checking --help.\0",
/*3*/     "ERROR: The confing file is wrongly formatted please check the documentation.\0",
/*4*/     "ERROR: The number of lines should be an integer. Please check --help for more informations.\0",
/*5*/     "ERROR: The inline value should be either True (0r 1) or False (or 0). Please check --help for more informations.\0",
/*6*/     "ERROR: The line size should be an integer. Please check --help for more informations.\0",
/*7*/     "ERROR: The write buffer size should be an integer greater than (LINES)*(LINESIZE). Please check --help for more informations.\0",
/*8*/     "UKNOWN ATTRIBUTE: The attribute passed to the -s or --setting option is not defined. Please check the --help for more informations.\0",
/*9*/     "ERROR: No filename was passed. Please check the --help for more informations.\0",
/*10*/    "ERROR: The number of lines should be at least 1.\0",
/*11*/    "ERROR: The number of character in a line should be at least 2.\0",
/*12*/    "ERROR: There was sa problem reading lines from the given file.\0",
/*13*/    "ERROR: The provided line number should be a positive integer.\0",
/*14*/    "ERROR: The given file has not enough lines to satisfy the from option.\0",
/*15*/    "UNKNOWN ERROR: This error is not defined in this module.\0"  
};

__attribute__((constructor))
void begin_exit(void){                                       // Debug tool to understand if the function has be correctly inisialised 
    #ifdef DEBUG
    printf("[SAFE_CLOSE] safe_exit module has been initialised\n");
    #ifndef GARBAGE
    printf("[SAFE_CLOSE] Warning: the module has been initialised without the garbage module\n");
    #endif
    #endif
}

void s_exit(const int exit_code, const int fd){                         // Safely exit the program by deallocating all the memory previously allocated and saved in garbage
    if (fd != -1){
        int err = close(fd);
        if (err == -1){
            system_error_exit("in setting (while trying to close the program)", -1); // I'll use -1 as a parameter so it doesn't try to close the same file again
        }
    }

    // Elimination of garbage
    #ifdef GARBAGE
    #ifdef DEBUG
    fprintf(stderr, "\n\n[SAFE_CLOSE] Starting the process of removing all remaining pointers...\n");
    #endif
    void* trash = remove_last(&garbage);
    while (trash != NULL){
        #ifdef DEBUG
        fprintf(stderr, "Removing %p\n", trash);
        #endif
        free(trash);
        trash = remove_last(&garbage);
    }
    #ifdef DEBUG
    fprintf(stderr, "Removing the garbage array\n");
    #endif
    free(garbage.array);
    #endif

    #ifdef DEBUG
    fprintf(stderr, "\n[SAFE_CLOSE] Safely exiting the program from safe_exit\n");
    #endif
    exit(exit_code);
}

void system_error_exit(const char* func_name, const int fd){            // Safely exit the program in case of system error by displaying on stderr the system error message
    close_windows();
    fprintf(stderr, "[ERROR] There was a system error in %s\n", func_name);
    fprintf(stderr, "[SYSTEM ERROR] ");
    fprintf(stderr, "%s", strerror(errno));
    s_exit(ECODE, fd);
}

void ncurses_error_exit(const char* msg, const int fd){           // Safely exit the program in case of a ncurse error by displaying a message error
    close_windows();
    fprintf(stderr, "[ERROR] %s\n", msg);
    s_exit(ECODE, fd);
}

void user_error_exit(const char* func_name, const int n_error, const int fd){ // Safely exit the program in case of user error by displaying a message about the error
    close_windows();
    int l_error = sizeof(errors)/sizeof(char*) - 1;
    fprintf(stderr, "[%s] User Error:\n", func_name);
    if (n_error>l_error || n_error<0) fprintf(stderr, "%s\n", errors[l_error]);
    else fprintf(stderr, "%s\n", errors[n_error]);
    s_exit(ECODE, fd);
}

void close_windows(){                                                         // Closes the windows and screen if already started
    // Elimination of opened windows if not null
    #ifdef READMODE
    #ifdef DEBUG
    fprintf(stderr, "\n[SAFE_CLOSE] Starting the process of closing all windows...\n");
    #endif
    for (int i = 0; i < 7; i++) {
        if (windows[i] == NULL) continue;
        delwin(windows[i]);
        #ifdef DEBUG
        fprintf(stderr, "Removed window: %p (number %d)\n", windows[i], i);
        #endif
        windows[i] = NULL;
    }
    
    if (screen != NULL){
        endwin();
        delscreen(screen);
        #ifdef DEBUG
        fprintf(stderr, "Removed screen: %p\n", screen);
        #endif
        screen = NULL;
    }
    fprintf(stderr, "\n\n");
    #endif
}