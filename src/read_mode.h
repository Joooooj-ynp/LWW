#ifndef READMODE
#define READMODE

#include "setting.h" // For the definirion of setting_t
#include <sys/types.h> // For the definition of off_t
#include <unistd.h>  // For the definition of ssize_t
#include <ncurses.h>  // For the definition of WINDOW and SCREEN

// types of line
#define NO_TYPE -1
#define NL_END 0 // /n ending
#define SP_END 1 // space ending
#define NO_END 2 // no end (-)
#define EOF_LINE 3 // last line of the file

// winows of ncurses
#define HEADER 0
#define LPAD 1
#define TEXT 2
#define RPAD 3
#define FILENAME 4
#define BLEFT 5
#define BRIGHT 6

extern SCREEN* screen;
extern WINDOW* windows[7];

// Structure definition of a word type. It allows to store and manages word read from the file and added to it.
typedef struct line_t{
    char* line;           // 8 byte -> actual text
    struct line_t* next;  // 8 byte -> next line
    struct line_t* prev;  // 8 byte -> previous line
    off_t offset;         // 8 byte -> offset from the start
    ssize_t length;       // 8 byte -> length of the line
    int chunk;            // 4 byte -> number of the line
    int type;             // 4 byte -> type of the line (ending with \n, ending with space, no ending, eof)
                          // Total should be 48 byte (no padding);         
} line_t;

int read_mode(setting_t settings, int argc, char** argv, int i);                                         // Answer to the -r or --read option by displaying the provided file.
ssize_t read_chunk(const int buff_size, const int fd, line_t* line);                                     // Read the file given as a parameter and cut it at the last space or 
                                                                                                         // put a "-" in the last character if the word is bigger than the 
                                                                                                         // buffersize.
ssize_t read_chunk_ahead(const int line_size, const int fd, line_t* line);                               // Reads a line that is before one already read. Follow the format of 
                                                                                                         // the function above.
line_t* c_line_t(const setting_t settings, const int fd);                                                // Allows to create a line_t node of the linked list.
void reset_line_t(line_t* r_line, const setting_t settings);                                             // Reset the struct fields to the original value.
line_t* update(const setting_t settings, line_t* line, const int fd, WINDOW* windows[], SCREEN* screen); // Prints the lines to the screen.
void dll_clear(line_t* start, line_t* na_line);                                                          // Cleans the linked list holding the read text.
off_t jump_to_line(const setting_t settings, const int line, line_t* na_line, int fd);                   // Saves in the offset, chunk, length and type of the line before the 
                                                                                                         // one to start reading.
#endif 