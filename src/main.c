/*
    Light-Weight Writer (LWW)

    This program aims to be a really simple but powerfull and hopefully light-weight alternative to nano or vim.

    Developped by Gioele Carlani.
    Last update 27 october 2026 (version 0.0.0).
*/
#include "safe_close/safe_close.h"
#include "help.h"
#include <stdio.h>
#include <string.h>



int main(int argc, char* argv[]){
    fprintf(stdout, "[MAIN] Initialising the Light-Weight Writer (LWW) program\n");

    if (argc==2 && (strcmp(argv[1], "--help")==0 || strcmp(argv[1], "-h")==0)){
        help();
    } else {
        user_error_exit("MAIN", UKNOWN_COMMAND);
    }

    fprintf(stdout, "[MAIN] Closing the program\n");
    s_exit(SCODE);
}