#ifndef SETTING
#define SETTING

int setting(int argc, char** argv, int i, int* buff_size, int* inl, int* line_size); // Answer the -s or --settings option. Sets the file passed after in the config 
                                                                                     // file without manually modifing it. 
int is_number(const char* s);                                                        // Checks whether a string contains only digits.

#endif