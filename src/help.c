/*
    This module provides the simple implementation of the -h or --help option for the LWW program.

    Developped by Gioele Carlani.
    Last update 2 November 2026 (version 0.0.0).
*/

#include "help.h"
#include <stdio.h>

void help(){ // Shows the -h or --help message on the stdin
    const char* msg = "Usage: lww [OPTIONS]\n\n" 
                      "This program aims to be a simple but powerful command line text editor, similar to nano or vim.\n" 
                      "It allows to open and modify and create textual files.\n\n"
                      "Options:\n"
                      "-h or --help                                                      Prints this message.\n"
                      "-r <filename> [from <line>] or --read <filename> [from <line>]    Allows to display in read mode only the given file (the file should be already an existing one)\n"
                      "                                                                  The from line option allows to read the file from the given line (if existing otherwise throws an error).\n"
                      "-s <ATTRIBUTE> <VALUE> or --setting <ATTRIBUTE> <VALUE>           Allows the user to modify the settings values without modifying the config file.\n"
                      "                                                                  The possible attributes are the following:\n"
                      "                                                                    - LINES sets the number of lines that should be displayed at once. The value should be an integer greter than 0 or 0 to set it to the\n" 
                      "                                                                      dimension of the screen.\n"
                      "                                                                    - INLINE if set to True the line will be save with a \\n character. The value should be True (1) or False (0).\n"
                      "                                                                    - LINESIZE sets the character in a line. The value should be an integer greater than 1 or  0 to set it to the dimension od the screen.\n"
                      "                                                                    - WRITEBUFFER sets the dimension of the write buffer, meaning the number of character the text editor saves in memory\n"
                      "                                                                      before writing to disk. The value should be an iteger greater than (LINES)*(LINESIZE) or 0 to set it to 3*(LINES)*(LINESEIZE).\n" 
                      "\n\n"
                      "This code has been developed by Gioele Carlani\n";
    fputs(msg, stdout);
}