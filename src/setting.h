#ifndef SETTING
#define SETTING

// Struct to better organize the settings parameters
typedef struct setting_t{
    int buff_size;
    int inl;
    int line_size;
} setting_t;


// Functions definition
int setting(int argc, char** argv, int i, setting_t* settings); // Answer the -s or --settings option. Sets the file passed after in the config file without manually 
                                                                // modifing it. 
int is_number(const char* s);                                   // Checks whether a string contains only digits.

#endif