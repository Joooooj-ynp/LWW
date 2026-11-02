#define ECODE -1
#define SCODE 0

#define TEST 0
#define UKNOWN_COMMAND 1
#define UKNOWN 2

#ifndef SAFE_CLOSE
#define SAFE_CLOSE // Definition of SAFE_CLOSE to check whether both modules are imported

void begin();
void s_exit(int exit_code);
void system_error_exit(char* func_name);
void user_error_exit(char* func_name, int n_error);

#endif