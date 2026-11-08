#ifndef READMODE
#define READMODE

#include "setting.h" // For the definirion of setting_t
#include <unistd.h>  // For the definition of ssize_t

// Structure definition of a word type. It allows to store and manages word read from the file and added to it.
typedef struct line_t{
    char* line;           // 8 byte
    struct line_t* next;  // 8 byte
    int length;           // 4 byte
    int chunk;            // 4 byte (if the line is in the first or second chunk)
                          // Total should be 24 byte (no padding);         
} line_t;

void read_mode(const setting_t settings, int argc, char** argv, int i);                        // Answer to the -r or --read option by displaying the provided file.
ssize_t read_chunk(const int buff_size, const int fd, char buffer[]);                          // Read the file given as a parameter and cut it at the last space or put a "-" in the last character 
                                                                                               // if the word is bigger than the buffersize.
line_t* format(const setting_t settings, char buffer[], int buff_size, const int fd);          // Allows to divide the buffer in lines of the specified dimension (setting.line_size). Creates a 
                                                                                               // linked list of the consecutive lines.
line_t* c_line_t(const setting_t settings, const int fd);                                      // Allows to create a line_t node of the linked list.
#endif 