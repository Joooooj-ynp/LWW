#ifndef SAFE_CLOSE
#define SAFE_CLOSE // Definition of SAFE_CLOSE to check whether both modules are imported

// Exit error code
#define ECODE -1
#define SCODE 0

// Index number of user error messages
#define TEST 0
#define UKNOWN_COMMAND 1
#define NO_ARGUMENT 2
#define CONFIG_ERROR 3
#define WRONG_N_LINES_T 4
#define WRONG_INLINE_T 5
#define WRONG_LINE_SIZE_T 6
#define WRONG_WRITE_BUFFER_T 7
#define WRONG_ATTR 8
#define NOFILENAME 9
#define WRONG_N_LINES 10
#define WRONG_LINE_SIZE 11
#define NO_LINES 12
#define WRONG_FROM_LINE 13
#define NE_LINES 14
#define UNKNOWN 15

// Errors array
extern const char* errors[];

// Definition of the functions in the module
void begin_exit(void);                                                        // Debug tool to understand if the function has be correctly inisialised 
void s_exit(const int exit_code, const int fd);                               // Safely exit the program by deallocating all the memory previously allocated and saved in 
                                                                              // garbage
void system_error_exit(const char* func_name, const int fd);                  // Safely exit the program in case of system error by displaying on stderr the system error 
                                                                              // message
void ncurses_error_exit(const char* func_name, const int fd);                 // Safely exit the program in case of a ncurse error by displaying a message error
void user_error_exit(const char* func_name, const int n_error, const int fd); // Safely exit the program in case of user error by displaying a message about the error
void close_windows();                                                         // Closes the windows and screen if already started
#endif