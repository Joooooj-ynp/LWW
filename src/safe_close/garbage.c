/*
    Garbage Module    

    This module implements a small garbage stack to collect all the pointers allocated during the execution of the file. If the safe_exit module has been linked
    this garantees no memory leakage since all the pointers saved in garbage are them freed by the other module.

    Developped by Gioele Carlani.
    Last update 8 November 2026 (version 0.0.2).
*/

#include <stdio.h>
#include <stdlib.h>
#include "safe_close.h"
#include "garbage.h"

stack_t garbage={NULL, 0, 0};

__attribute__((constructor))
void begin_garabage(void){                                     // Debug tool to understand if the function has be correctly inisialised 
    c_stack(&garbage);
    #ifdef DEBUG
    printf("[GARBAGE] garbage module has been initialised\n");
    #ifndef SAFE_CLOSE
    printf("[GARBAGE] Warning: the module has been initialised without the safe_close module\n"); // Impossibile but still worth checking
    #endif
    #endif
}

void c_stack(stack_t* stack){                                  // Create the stack by allocating the array variable (can fail but no file has yet been opened)
    stack->array = malloc((size_t)(IN_SIZE*sizeof(void*)));
    if (stack->array == NULL){
        system_error_exit("garbage module (failed to create the stack)\0", -1);
    }
    stack->size = IN_SIZE;
    stack->end = 0;
}                   

void add_el(stack_t* stack, void* el, const int fd){          // Add element in the last spot of the stack, automatically reallocate te stack
    if (stack->end >= (stack->size-2)){
        int new_size = (stack->size < MAX)? (stack->size)*2 : (stack->size)+MAX; // If the stack ha less than 1024 elements it size gets double otherwise increased 
                                                                                 // by 1024
        void** temp = realloc(stack->array, (size_t)(new_size*sizeof(void*)));
        if (temp == NULL){
            system_error_exit("gabarge module (failed to realloc the stack)\0", fd);
        }
        stack->array = temp;
        stack->size = new_size;
    }

    stack->array[(stack->end)++] = el;
}

void* remove_last(stack_t* stack){                            // Remove the last element of the stack and return it if present, otherwise NULL (cannot fail so no fd is needed)
    if (stack->end <= 0) return NULL;
    int i = --(stack->end); // Index of the last element
    void* last = stack->array[i];
    stack->array[i] = NULL;
    return last;
}


void remove_el_index(stack_t* stack, int i){                  // Remove the element at index i, if not present prints a warning message (cannot fail so no fd is needed)
    if (i < 0 || i >= stack->end){
        fprintf(stdout, "[GARBAGE] WARNING: index out of range for the garbage stack\n");
        return;
    }
    int j = --(stack->end); // Index of the last element
    stack->array[i] = stack->array[j]; // swaps the to elements and sets the last one to NULL
    stack->array[j] = NULL; 
}

// Safe version of the common C allocators
void* s_malloc(size_t size, const int fd){                    // Safely implements the malloc allocation by saving the given pointer in garbage
    void* new_ptr = malloc(size);
    if (new_ptr == NULL){
        system_error_exit("gabarge module (failed in s_malloc)\0", fd);
    }

    add_el(&garbage, new_ptr, fd);
    return new_ptr;
}

void s_free(void* ptr){                                       // Safely removes an elemnt by removing it from the garbage (cannot fail so no fd is needed)
    int i = -1;
    for (i = 0; i<garbage.end; i++){  // Probably not the best way to do it (an hashmap would be faster, by a lot)
        if (garbage.array[i] == ptr) break;
    }

    if (i == garbage.end){ // Checks if the pointer is in the stack
        fprintf(stdout, "[GARBAGE] WARNING: pointer not found in the garbage stack\n");
        return;
    }

    remove_el_index(&garbage, i);
    free(ptr);
}

void* s_calloc(size_t num, size_t size, const int fd){        // Safely implements the calloc allocation by saving the given pointer in garbage
    void* new_ptr = calloc(num, size);
    if (new_ptr == NULL){
        system_error_exit("gabarge module (failed in s_calloc)\0", fd);
    }

    add_el(&garbage, new_ptr, fd);
    return new_ptr;
}

void* s_realloc(void* ptr, size_t new_size, const int fd){    // Safely implements the realloc allocation by saving the given pointer in garbage
    int i = -1;
    for (i = 0; i<garbage.end; i++){ // Probably not the best way to do it (an hashmap would be faster, by a lot)
        if (garbage.array[i] == ptr) break;
    }

    if (i == garbage.end){ // Checks if the pointer is in the stack
        fprintf(stdout, "[GARBAGE] WARNING: pointer not found in the garbage stack\n");
        return NULL;
    } 

    void* new_ptr = realloc(ptr, new_size);
    if (new_ptr == NULL){
        system_error_exit("gabarge module (failed in s_realloc)\0", fd);
    }

    garbage.array[i] = new_ptr;
    return new_ptr;
}