#include "help.h"
#include <stdio.h>

void help(){
    fprintf(stdout, "\n\n\nUsage: lww [OPTIONS]\n\n This program aims to be a simple but powerful command line text editor, similar to nano or vim.\n It allows to open and modify and create textual files\n\n Options:\n -h or --help          Prints this message\n \n\nThis code has been developed by Gioele Carlani\n\n\n");
}