/*
    Safe Exit Module

    This module has been created to safely exit a program handling booth the errors that maya rose during execution and freeing the the allocated memory during 
    execution. 
    The convention used by this program is to exit the code with 0 or a non-negative number in case of no errors and -1 in case of errors. 
    The errors array should be updated with the standard message for each error in the program.

    Developped by Gioele Carlani.
    Last update 2 November 2026 (version 0.0.0).
*/

#include "safe_close.h"
#include "garbage.h"
#include <stdio.h>
#include <sys/types.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

char* errors[]={
    "TEST ERROR: Not a real error but just a debug feature.\0",
    "UKNOWN COMMAND: This command is not defined. Try checking --help.\0",
    "UNKNOWN ERROR: This error is not defined in this module.\0"  
};

__attribute__((constructor))
void begin_exit(){                                   // Debug tool to understand if the function has be correctly inisialised 
    printf("[SAFE_CLOSE] safe_exit module has been initialised\n");
    #ifndef GARBAGE
    printf("[SAFE_CLOSE] Warning: the module has been initialised without the garbage module\n");
    #endif
    printf("\n");
}

void s_exit(int exit_code){                         // Safely exit the program by deallocating all the memory previously allocated and saved in garbage
    #ifdef GARBAGE
    fprintf(stdout, "\n\n[SAFE_CLOSE] Starting the process of removing all remaining pointers...\n");
    void* trash = remove_last(&garbage);
    while (trash != NULL){
        fprintf(stdout, "Removing %p\n", trash);
        free(trash);
        trash = remove_last(&garbage);
    }
    fprintf(stdout, "Removing the garbage array\n");
    free(garbage.array);
    #endif

    fprintf(stdout, "\n[SAFE_CLOSE] Safely exiting the program from safe_exit\n");
    exit(exit_code);
}

void system_error_exit(char* func_name){            // Safely exit the error in case of system error by displaying on stderr the system error message
    fprintf(stderr, "[ERROR] There was a system error in %s", func_name);
    fprintf(stderr, "[SYSTEM ERROR]\n");
    fprintf(stderr, "%s", strerror(errno));
    s_exit(ECODE);
}

void user_error_exit(char* func_name, int n_error){ // Safely exit the program in case of user error by displaying a message about the error
    int l_error = sizeof(errors)/sizeof(char*) - 1;
    fprintf(stderr, "\n[%s] User Error:\n", func_name);
    if (n_error>l_error || n_error<0) fprintf(stderr, "%s\n", errors[l_error]);
    else fprintf(stderr, "%s\n", errors[n_error]);
    s_exit(ECODE);
}