#ifndef READMODE
#define READMODE

#include "setting.h" // For the definirion of setting_t
#include <unistd.h>  // For the definition of ssize_t
#include <ncurses.h>  // For the definition of WINDOW and SCREEN

// Structure definition of a word type. It allows to store and manages word read from the file and added to it.
typedef struct line_t{
    char* line;           // 8 byte
    struct line_t* next;  // 8 byte
    struct line_t* prev;  // 8 byte
    ssize_t length;           // 4 byte
    int chunk;            // 4 byte (if the line is in the first or second chunk)
                          // Total should be 32 byte (no padding);         
} line_t;

void read_mode(const setting_t settings, int argc, char** argv, int i);                                  // Answer to the -r or --read option by displaying the provided file.
ssize_t read_chunk(const int buff_size, const int fd, line_t* line);                                     // Read the file given as a parameter and cut it at the last space or put a "-" in the last character 
                                                                                                         // if the word is bigger than the buffersize.
line_t* c_line_t(const setting_t settings, const int fd);                                                // Allows to create a line_t node of the linked list.
void display(const setting_t settings, line_t* head, const int fd, const char* fn);                      // Creates the new terminal, shows the content of the file and manages key
                                                                                                         // inputs.
line_t* update(const setting_t settings, line_t* line, const int fd, WINDOW* windows[], SCREEN* screen); // Prints the lines to the screen.
#endif 