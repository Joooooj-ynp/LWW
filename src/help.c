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
                      "-h or --help                                                  Prints this message.\n"
                      "-r <filename> [from line] or --read <filename> [from line]    Allows to display in read mode only the given file (the file should be already an existing one)\n";
                      "                                                              The from line option allows to read the file from the given line (if existing otherwise throws an error).\n"
                      "-s <ATTRIBUTE> <VALUE> or --setting <ATTRIBUTE> <VALUE>       Allows the user to modify the settings values without modifying the config file.\n"
                      "                                                              The possible attributes are the following:\n"
                      "                                                                - LINES sets the number of lines that should be displayed at once (value should be an integer)\n"
                      "                                                                - INLINE if set to True the line will be save with a \\n character (value should be True or False)\n"
                      "                                                                - LINESIZE sets the character in a line (value should be an integer)\n"
                      "\n\n"
                      "This code has been developed by Gioele Carlani\n";
    fputs(msg, stdout);
}