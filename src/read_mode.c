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
        int n_char = read_chunk(settings.line_size, fd, curr_line->line);
        if (n_char == -1){
            system_error_exit("in read_mode (while reading the given file)\0", fd);
        }
        curr_line->length = n_char;
        curr_line->chunk = j + 1;

        if (n_char == 0){ // End of the file
            curr_line->next = NULL;
            break;
        }

        curr_line->next = (j < (settings.n_lines - 1)) ? c_line_t(settings, fd) : NULL;
        curr_line = curr_line->next;
    }

    display(settings, head, fd, filename);

    if (close(fd) == -1){
        system_error_exit("in read_mode (while trying to close the given file)\0", -1);
    }
}

ssize_t read_chunk(const int line_size, const int fd, line_t* line){                           // Read the file given as a parameter and cut it at the last space or put a "-" in the last character 
                                                                                               // if the word is bigger than the buffersize
    off_t offset = 0;
    ssize_t n_char = 0;
    n_char = read(fd, buffer, (line_size + 1));
    ssize_t char_read = 0;

    if (n_char < line_size + 1) { // Reached the end of the file
        return n_char;
    };

    ssize_t index = 0;
    int last_space = 0;
    for (index; index < n_char; index++){
        if (buffer[(int)(index)] == ' '){
            last_space = index;          // The index of the last space
        } else if (buffer[(int)(index)] == '\n'){
            buffer[(int)(index)] = '\0'; // The first '\n becomes the end of line
            break;
        }
    }

    if (index == n_char){ // Case with no \n
        index--;
        if (last_space == 0) {
            buffer[(int)(index-1)] = '-';
            buffer[(int)(index)] = '\0';
            index = index - 2;
            char_read = index + 1; 
        } else {
            buffer[(int)(last_space)] = '\0';
            index = last_space;
            char_read = index; // I don't count the space
        }
    } else {
        char_read = index - 1;  // I don't coun't the new_line (the index is always one bigger than the end)
    }

    offset = (off_t)(index - n_char + 1);
    lseek(fd, offset, SEEK_CUR);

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
    line_t *curr = NULL, *start = NULL, *next = NULL;
    SCREEN* screen = newterm(NULL, stdout, stdin); 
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
    WINDOW* header = newwin(5, cols, 0, 0);
    WINDOW* lpad = newwin(settings.n_lines+2, 6, 5, 0);
    WINDOW* text = newwin(settings.n_lines+2, cols-12, 5, 6);
    WINDOW* rpad = newwin(settings.n_lines+2, 6, 5, (cols-6));
    WINDOW* filename = newwin(5, cols, (7+settings.n_lines), 0);
    WINDOW* bleft = newwin(6, cols/2, (12+settings.n_lines), 0);
    WINDOW* bright = newwin(6, cols - cols/2, (12+settings.n_lines), cols/2);

    if (header == NULL || lpad == NULL || rpad == NULL || text == NULL || filename == NULL || bleft == NULL || bright == NULL){
        endwin();
        ncurses_error_exit("There was an error configuring the windows necessary for the programm\0", fd);
    }

    mvwprintw(header, 2, 4, "LWW developed by Gioele Carlani");
    wattron(filename, A_REVERSE);
    mvwprintw(filename, 2, 4, "%s", fn);
    wattroff(filename, A_REVERSE);
    mvwprintw(bleft, 1, 4, "q or Q  to exit");
    mvwaddch(bleft, 2, 4, ACS_DARROW);   // ↓
    mvwprintw(bleft, 2, 5, " or s to scrolldown");
    mvwaddch(bright, 1, 4, ACS_UARROW);  // ↑
    mvwprintw(bright, 1, 5, " or w to scrollup");

    wborder(header, ' ', ' ', ' ', '=', ' ', ' ', '=', '='); // Separation on header
    wborder(filename, ' ', ' ', '=', '=', '=', '=', '=', '='); // Separation on filename

    // To check if the windows are working
    //box(header, 0, 0);
    //box(lpad, 0, 0);
    //box(text, 0, 0);
    //box(rpad, 0, 0);
    //box(filename, 0, 0);
    //box(bleft, 0, 0);
    //box(bright, 0, 0);

    // Printing text
    curr = head;
    next = head;
    start = head;
    int i = 1;
    do {
        curr = next;
        if (curr == NULL) {
            delwin(header);
            delwin(lpad);
            delwin(text);
            delwin(rpad);
            delwin(filename);
            delwin(bleft);
            delwin(bright);
                
            endwin();
            delscreen(screen);
            user_error_exit("READ_MODE", NO_LINES, fd);
        }
        if (curr->length == 0){
            wattron(text, A_REVERSE);
            mvwprintw(text, i, 1, "END OF FILE REACHED");
            wattron(text, A_REVERSE);
            break;
        }
        mvwprintw(text, i, 1, "%s", curr->line);
        mvwprintw(lpad, i++, 1, "%d.", curr->chunk);
        #ifdef DEBUG
        mvwprintw(rpad, i, 1, "%d", curr->length);
        #endif
        next = curr->next;
    } while (next != NULL); 
    
    wnoutrefresh(header);
    wnoutrefresh(lpad);
    wnoutrefresh(text);
    wnoutrefresh(rpad);
    wnoutrefresh(filename);
    wnoutrefresh(bleft);
    wnoutrefresh(bright);

    doupdate();

    while (1){
        int c = getch();

        switch (c){
            case 'q':
            case 'Q':
                delwin(header);
                delwin(lpad);
                delwin(text);
                delwin(rpad);
                delwin(filename);
                delwin(bleft);
                delwin(bright);
                    
                endwin();
                delscreen(screen);
                return; // Exit the function
            case 's':
            case 'S':
            case KEY_DOWN: 
                if (curr->length == 0) continue; // End of file reached
                line_t* new_line = c_line_t(settings, fd);
                int n_char = read_chunk(settings.line_size, fd, new_line->line);
                if (n_char == -1){
                    delwin(header);
                    delwin(lpad);
                    delwin(text);
                    delwin(rpad);
                    delwin(filename);
                    delwin(bleft);
                    delwin(bright);

                    endwin();
                    delscreen(screen);
                    system_error_exit("in read_mode (while reading the given file)\0", fd);
                }
                new_line->length = n_char;
                new_line->chunk = curr->chunk + 1;
                new_line->next = NULL;
                curr->next = new_line;
                
                // Display lines
                werase(text);
                werase(lpad);
                #ifdef DEBUG
                werase(rpad);
                #endif 
                start = start->next;
                curr = start;
                next = start;
                i = 1;
                do {
                    curr = next;
                    if (curr == NULL) {
                        delwin(header);
                        delwin(lpad);
                        delwin(text);
                        delwin(rpad);
                        delwin(filename);
                        delwin(bleft);
                        delwin(bright);

                        endwin();
                        delscreen(screen);
                        user_error_exit("READ_MODE", NO_LINES, fd);
                    }

                    if (curr->length == 0){
                        wattron(text, A_REVERSE);
                        mvwprintw(text, i, 1, "END OF FILE REACHED");
                        wattron(text, A_REVERSE);
                        break;
                    }
                    mvwprintw(text, i, 1, "%s", curr->line);
                    mvwprintw(lpad, i, 1, "%d.", curr->chunk);
                    #ifdef DEBUG
                    mvwprintw(rpad, i, 1, "%d", curr->length);
                    #endif
                    i++;
                    next = curr->next;
                } while (next != NULL); 
        }

        wnoutrefresh(lpad);
        wnoutrefresh(text);
        wnoutrefresh(rpad);

        doupdate();

    }
}