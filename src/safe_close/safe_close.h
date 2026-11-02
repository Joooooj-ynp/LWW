#ifndef SAFE_CLOSE
#define SAFE_CLOSE // Definition of SAFE_CLOSE to check whether both modules are imported

// Exit error code
#define ECODE -1
#define SCODE 0

// Index number of user error messages
#define TEST 0
#define UKNOWN_COMMAND 1
#define UKNOWN 2

// definition of the functions in the module
void begin_exit();                                  // Debug tool to understand if the function has be correctly inisialised 
void s_exit(int exit_code);                         // Safely exit the program by deallocating all the memory previously allocated and saved in garbage
void system_error_exit(char* func_name);            // Safely exit the error in case of system error by displaying on stderr the system error message
void user_error_exit(char* func_name, int n_error); // Safely exit the program in case of user error by displaying a message about the error

#endif