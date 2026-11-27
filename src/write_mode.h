#ifndef WRITEMODE
#define WRITEMODE

#include <sys/types.h> // For the definition of off_t

// Struct for buffering and saving the modified text. Allows to limit the overhead caused by the linked list and to have a single text to save.
typedef struct wbuffer{ 
    off_t offset;      // 8 byte -> definies the offset of the first modified character not yet saved
    ssize_t n_char;    // 8 byte -> n of character written
    char text[];       // setting.wbuffer -> VLA containing the actual modified text
                       // Total should be 16 + settings.wbuffer [bytes] (no padding)
} wbuffer;

#endif