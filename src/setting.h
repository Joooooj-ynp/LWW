#ifndef SETTING
#define SETTING

// Struct to better organize the settings parameters
typedef struct setting_t{
    int n_lines;
    int inl;
    int line_size;
    int wbuffer; 
} setting_t;


// Functions definition
int setting(int argc, char** argv, int i, setting_t* settings);                                      // Answer the -s or --settings option. Sets the file passed after in the
                                                                                                     // config file without manually modifing it. 
int is_number(const char* s);                                                                        // Checks whether a string contains only digits.
void write_config(const setting_t settings);                                                         // Write in the config file the given values in settings.
void read_value(const char* attr, const char* value, setting_t* settings, const char* func, int fd); // Reads a saves a value from cmd line or config file
#endif