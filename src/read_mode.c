/*
    This modules answers the -r or --read mode by opening and displaying a textual file passed by argument. 

    Developped by Gioele Carlani.
    Last update 13 November 2026 (version 0.0.0).
*/
#include "read_mode.h"
#include "safe_close/garbage.h"
#include "safe_close/safe_close.h"
#include "setting.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <ncurses.h>
#define HEADER 0
#define LPAD 1
#define TEXT 2
#define RPAD 3
#define FILENAME 4
#define BLEFT 5
#define BRIGHT 6


#define MAX_F(x, y) ((x) > (y)) ? (x) : (y)

void read_mode(const setting_t settings, int argc, char** argv, int i){                        // Answer to the -r or --read option by displaying the provided file.
    char* filename = argv[++i]; // The next parameter should be the text filename
    if (filename == NULL){  // argc ends with a NULL pointer
        user_error_exit("READ MODE\0", NOFILENAME, -1);
    }

    int fd = open(filename, O_RDONLY);
    if (fd == -1){
        system_error_exit("read_mode (while opening the given file)\0", -1); // The file has not been opened yet
    }

    ssize_t n_char = 0;
    line_t* head = c_line_t(settings, fd);
    line_t* curr_line = head;
    for (int j=0; j < settings.n_lines && curr_line!=NULL; j++){
        ssize_t n_char = read_chunk(settings.line_size, fd, curr_line);
        
        if (n_char == -1){ // Read error
            system_error_exit("in read_mode (while reading the given file)\0", fd);
        } else if (n_char == 0){ // End of the file
            curr_line->next = NULL;
            break;
        }

        if (j < (settings.n_lines - 1)){
            curr_line->next = c_line_t(settings, fd);
            curr_line->next->prev = curr_line;
            curr_line = curr_line->next;
        } else {
            curr_line->next = NULL;
            curr_line = NULL;
        }
    }

    display(settings, head, fd, filename);

    if (close(fd) == -1){
        system_error_exit("in read_mode (while trying to close the given file)\0", -1);
    }
}

ssize_t read_chunk(const int line_size, const int fd, line_t* line){                           // Read the file given as a parameter and cut it at the last space or put a "-" in the 
                                                                                               // last character if the word is bigger than the buffersize
    off_t offset = 0;
    ssize_t n_char = 0;
    line->chunk = (line->prev == NULL) ? 1 : ((line->prev->chunk) + 1);
    n_char = read(fd, line->line, (line_size + 1));
    if (n_char == -1) return -1;
    ssize_t char_read = 0;

    ssize_t index = 0;
    int last_space = 0;
    for (index; index < n_char; index++){
        if (line->line[(int)(index)] == ' '){
            last_space = index;          // The index of the last space
        } else if (line->line[(int)(index)] == '\n'){
            line->line[(int)(index)] = '\0'; // The first '\n becomes the end of line
            break;
        }
    }

    if (index == n_char){ // Case with no \n
        if (n_char < (line_size + 1)){ // End of file reached
            line->length = n_char;
            return n_char;
        }
        index--;
        if (last_space == 0) {
            line->line[(int)(index-1)] = '-';
            line->line[(int)(index)] = '\0';
            index = index - 2;
            char_read = index + 1; 
        } else {
            line->line[(int)(last_space)] = '\0';
            index = last_space;
            char_read = index; 
        }
    } else {
        char_read = index - 1;  
    }

    offset = (off_t)(index - n_char + 1);
    lseek(fd, offset, SEEK_CUR);

    line->length = char_read;
    return char_read;
}

line_t* c_line_t(const setting_t settings, const int fd){                                       // Allows to create a line_t node of the linked list.
    line_t* line = (line_t*)s_malloc(sizeof(line_t), fd); // Technically line_t holds is 24 bytes
    line->line = (char*)s_calloc((size_t)(settings.line_size+1), sizeof(char), fd); // The last space is for the \0 character
    line->line[settings.line_size] = '\0';
    line->next = NULL;
    line->prev = NULL;
    line->length = 0;
    line->chunk = 0;
    return line;
}

void display(const setting_t settings, line_t* head, const int fd, const char* fn){            // Creates the new terminal, shows the content of the file and manages key
                                                                                               // inputs.
    line_t *curr = NULL, *start = head;
    SCREEN* screen = newterm(NULL, stdout, stdin); 
    WINDOW* windows[7] = {NULL};
    if (screen == NULL) ncurses_error_exit("There was an error in read mode (while initializing ncurses)\0", fd);

    set_term(screen);

    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    int old_curs = curs_set(0);
    refresh();

    // Check the dimension of the terminal
    int rows = 0, cols = 0;
    getmaxyx(stdscr, rows, cols);
    // Minimum number of rows -> 5 (header) + settings.n_lines + 2 (top and bottom) + 4 (filename) + 6 (options)
    // Minimum number of cols -> max( 6 (left padding) + settings.line_size + 2 (left and right) + 6 (right padding), 24 (↓ or s to scrolldown) * 2)
    if (((17 + settings.n_lines) > rows) || ((MAX_F(14+settings.line_size, 48)) > cols)) {
        endwin();
        delscreen(screen);
        ncurses_error_exit("The window is not wide enough. Please change the LINES or LINESIZE setting or open the programe in a wider window\0", fd);
    }

    // Creating the windows for a better look
    windows[HEADER]= newwin(5, cols, 0, 0);
    windows[LPAD]= newwin(settings.n_lines+2, 6, 5, 0);
    windows[TEXT]= newwin(settings.n_lines+2, cols-12, 5, 6);
    windows[RPAD]= newwin(settings.n_lines+2, 6, 5, (cols-6));
    windows[FILENAME]= newwin(5, cols, (7+settings.n_lines), 0);
    windows[BLEFT]= newwin(6, cols/2, (12+settings.n_lines), 0);
    windows[BRIGHT]= newwin(6, cols - cols/2, (12+settings.n_lines), cols/2);

    for (int i = 0; i < 7; i++){
        if (windows[i]!=NULL) continue;
        endwin();
        delscreen(screen);
        ncurses_error_exit("There was an error configuring the windows necessary for the programm\0", fd);
    }

    mvwprintw(windows[HEADER], 2, 4, "LWW developed by Gioele Carlani");
    mvwprintw(windows[BLEFT], 1, 4, "q or Q  to exit");
    mvwaddch(windows[BLEFT], 2, 4, ACS_DARROW);   // ↓
    mvwprintw(windows[BLEFT], 2, 5, " or s to scrolldown");
    mvwaddch(windows[BRIGHT], 1, 4, ACS_UARROW);  // ↑
    mvwprintw(windows[BRIGHT], 1, 5, " or w to scrollup");
    wattron(windows[FILENAME], A_REVERSE);
    mvwprintw(windows[FILENAME], 2, 4, "%s", fn);
    wattroff(windows[FILENAME], A_REVERSE);

    wborder(windows[FILENAME], ' ', ' ', '=', '=', '=', '=', '=', '='); // Separation on filename
    wborder(windows[HEADER], ' ', ' ', ' ', '=', ' ', ' ', '=', '='); // Separation on header

    wnoutrefresh(windows[HEADER]);
    wnoutrefresh(windows[FILENAME]);
    wnoutrefresh(windows[BLEFT]);
    wnoutrefresh(windows[BRIGHT]);

    doupdate();

    // To check if the windows are working
    //box(header, 0, 0);
    //box(lpad, 0, 0);
    //box(text, 0, 0);
    //box(rpad, 0, 0);
    //box(filename, 0, 0);
    //box(bleft, 0, 0);
    //box(bright, 0, 0);

    // Printing text
    curr = update(settings, head, fd, windows, screen);

    while (1){
        werase(windows[FILENAME]);
        wborder(windows[FILENAME], ' ', ' ', '=', '=', '=', '=', '=', '='); // Separation on filename
        wattron(windows[FILENAME], A_REVERSE);
        mvwprintw(windows[FILENAME], 2, 4, "%s", fn);
        wattroff(windows[FILENAME], A_REVERSE);

        int c = getch();

        switch (c){
            case 'q':
            case 'Q':
                for (int i = 0; i < 7; i++) delwin(windows[i]);
                    
                endwin();
                delscreen(screen);
                return; // Exit the function

            case 's':
            case 'S':
            case KEY_DOWN: 

                if (curr->length == 0) continue; // End of file reached

                if (curr->next == NULL){ // The next line has not been read yet
                    line_t* new_line = c_line_t(settings, fd);
                    new_line->prev = curr;
                    curr->next = new_line;
                    int n_char = read_chunk(settings.line_size, fd, new_line);
                    if (n_char == -1){
                        for (int i = 0; i < 7; i++) delwin(windows[i]);

                        endwin();
                        delscreen(screen);
                        system_error_exit("in read_mode (while reading the given file)\0", fd);
                    }
                }
                
                
                // Display line
                start = start->next;
                curr = update(settings, start, fd, windows, screen);

                break;

            case 'w':
            case 'W':
            case KEY_UP:
                if (start->prev == NULL) continue;

                start = start->prev;
                curr = update(settings, start, fd, windows, screen);

                break;

            default: 
                wattron(windows[FILENAME], A_REVERSE);
                mvwprintw(windows[FILENAME], 2, 4, "Uknown key. Please press one of the key below.");
                wattroff(windows[FILENAME], A_REVERSE);
        }

        wnoutrefresh(windows[FILENAME]);
        doupdate();

    }
}

line_t* update(const setting_t settings, line_t* line, const int fd, WINDOW* windows[], SCREEN* screen){ // Prints the lines to the screen.
    line_t* start = line;
    line_t* curr = line;
    line_t* next = line;

    werase(windows[TEXT]);
    werase(windows[LPAD]);
    #ifdef DEBUG
    werase(windows[RPAD]);
    #endif 

    for (int i = 1; i <= settings.n_lines; i++){
        curr = next;

        if (curr == NULL){
            for (int j=0; j<7; j++) delwin(windows[j]);

            endwin();
            delscreen(screen);
            user_error_exit("READ_MODE", NO_LINES, fd);
        }
        
        if (curr->length == 0){
            wattron(windows[TEXT], A_REVERSE);
            mvwprintw(windows[TEXT], i, 1, "END OF FILE REACHED");
            wattroff(windows[TEXT], A_REVERSE);
            break;
        }

        mvwprintw(windows[TEXT], i, 1, "%s", curr->line);
        mvwprintw(windows[LPAD], i, 1, "%d.", curr->chunk);
        #ifdef DEBUG
        mvwprintw(windows[RPAD], i, 1, "%d", curr->length);
        #endif
        next = curr->next;
    }

    wnoutrefresh(windows[LPAD]);
    wnoutrefresh(windows[TEXT]);
    #ifdef DEBUG
    wnoutrefresh(windows[RPAD]);
    #endif

    doupdate();

    return curr;
}