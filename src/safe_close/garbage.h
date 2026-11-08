#ifndef GARBAGE
#define GARBAGE

#include <stddef.h>

// Defining garbage magic numbers
#define IN_SIZE 128 // Initial size
#define MAX 1024    // Initially the stack reallocates double its size, after the 1024th element it size increase only by 1024

typedef struct stack_t{ // Structure saving all the allocated pointers to safely free them at the end of execution
                        // work as a simple stack (maybe not the best data structure)
    void** array;
    int size;
    int end; 
} stack_t;

extern stack_t garbage;

void begin_garbage(void);                                     // Debug tool to understand if the function has be correctly inisialised 

// Functions for creating and managing the stack
void c_stack(stack_t* stack);                                 // Create the stack by allocating the array variable (can fail but no file has yet been opened)
void add_el(stack_t* stack, void* el, const int fd);          // Add element in the last spot of the stack, automatically reallocate te stack
void* remove_last(stack_t* stack);                            // Remove the last element of the stack and return it if present, otherwise NULL (cannot fail so no fd is needed)
void remove_el_index(stack_t* stack, int i);                  // Remove the element at index i, if not present prints a warning message (cannot fail so no fd is needed)

// Safe version of the common C allocators
void* s_malloc(size_t size, const int fd);                    // Safely implements the malloc allocation by saving the given pointer in garbage
void s_free(void* ptr);                                       // Safely removes an elemnt by removing it from the garbage (cannot fail so no fd is needed)
void* s_calloc(size_t num, size_t size, const int fd);        // Safely implements the calloc allocation by saving the given pointer in garbage
void* s_realloc(void* ptr, size_t new_size, const int fd);    // Safely implements the realloc allocation by saving the given pointer in garbage

#endif