/*
    This module provides the simple implementation of the -h or --help option for the LWW program.

    Developped by Gioele Carlani.
    Last update 2 November 2026 (version 0.0.0).
*/

#include "help.h"
#include <stdio.h>

void help(){ // Shows the -h or --help message on the stdin
    fprintf(stdout, "\n\n\nUsage: lww [OPTION]\n\n This program aims to be a simple but powerful command line text editor, similar to nano or vim.\n It allows to open and modify and create textual files\n\nOptions:\n-h or --help          Prints this message\n\n\nThis code has been developed by Gioele Carlani\n\n\n");
}