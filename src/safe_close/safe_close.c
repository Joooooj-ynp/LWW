/*
    Safe Exit Module

    This module has been created to safely exit a program handling booth the errors that maya rose during execution and freeing the the allocated memory during 
    execution. 
    The convention used by this program is to exit the code with 0 or a non-negative number in case of no errors and -1 in case of errors. 
    The errors array should be updated with the standard message for each error in the program.

    It includes the following functions:
    - void s_exit(int exit_code)                         -> Safetly closes the program eliminating all the allocated memory
    - void system_error_exit(char* func_name)            -> It manages the the error cause by a system call writing on stderr a report of the error
    - void user_error_exit(char* func_name, int n_error) -> It manages the the error cause by a user input writing on stderr a report of the error

    Developped by Gioele Carlani.
    Last update 27 october 2026 (version 0.0.0).
*/

#include "safe_close.h"
#include <stdio.h>
#include <sys/types.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

char* errors[]={
    "TEST ERROR: Not a real error but just a debug feature.\0",
    "UKNOWN COMMAND: This command is not defined. Try checking --help.\0"
    "UNKNOWN ERROR: This error is not defined in this module.\0"  
};

__attribute__((constructor))
void begin(){
    printf("[SAFE_EXIT] safe_exit module has been initialised\n");
    #ifndef GARBAGE
    printf("[SAFE_EXIT] Warning: the module has been initialised without the garbage module\n\n");
    #endif

}

void s_exit(int exit_code){
    // This function is the exiting the code in every case (success or failure). Uses exit_code as the exit code of the program.

    #ifdef GARBAGE
    for (int i=0; i<garbage->last; i++){
        if (garbage->array[i]==NULL) continue;
        free(garbage->array[i]);
        garbage->array[i]=NULL;
    }
    free(garbage);
    #endif

    fprintf(stdout, "\n[SAFE_EXIT] Safely exiting the program from safe_exit\n");
    //fprintf(stdout, "[SAFE_EXIT] code %d\n", exit_code);
    exit(exit_code);
}

void system_error_exit(char* func_name){
    // This function prints on stderr a message error explaining what was the error. Uses func_name to explain where the error appened.

    fprintf(stderr, "[ERROR] There was a system error in %s", func_name);
    fprintf(stderr, "[SYSTEM ERROR]\n");
    fprintf(stderr, "%s", strerror(errno));
    s_exit(ECODE);
}

void user_error_exit(char* func_name, int n_error){
    // This function prints on stderr a message error explaining what was the error. Uses func_name to explain where the error appened and n_error to identify the user 
    // error.

    int l_error = sizeof(errors)/sizeof(char*) - 1;
    fprintf(stderr, "\n[%s] User Error:\n", func_name);
    if (n_error>l_error || n_error<0) fprintf(stderr, "%s\n", errors[l_error]);
    else fprintf(stderr, "%s\n", errors[n_error]);
    s_exit(ECODE);
}