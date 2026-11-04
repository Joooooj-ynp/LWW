#ifndef READMODE
#define READMODE

// Structure definition of a word type. It allows to store and manages word read from the file and added to it.
typedef struct word_t{
    char* word;
    world_t* next;
    int length;
    int modified;
} word_t;

void read_mode(setting_t setting, char* filename); // Answer to the -r or --read option by displaying the provided file.

#endif 