/*
    This modules answers the -r or --read mode by opening and displaying a textual file passed by argument. 

    Developped by Gioele Carlani.
    Last update 29 November 2026 (version 0.0.0).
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
#include <errno.h>

#define MAX_F(x, y) ((x) > (y)) ? (x) : (y)

SCREEN* screen = NULL;
WINDOW* windows[7] = {NULL};

int read_mode(setting_t settings, int argc, char** argv, int i){                              // Answer to the -r or --read option by displaying the provided file.
    char* filename = argv[++i]; // The next parameter should be the text filename
    int st_line = 0;
    if (filename == NULL){  // argc ends with a NULL pointer
        user_error_exit("READ MODE\0", NOFILENAME, -1);
    }

    char* option = argv[++i];
    if ((option!=NULL) && (strcmp(option, "from") == 0)){
        char* value = argv[++i];
        if (!is_number(value)) user_error_exit("READ MODE", WRONG_FROM_LINE, -1);
        errno = 0;
        st_line = strtol(value, NULL, 10) - 1;
        if (errno != 0) system_error_exit("read_mode (while reading the given line number)\0", -1);
    } else --i;

    int fd = open(filename, O_RDONLY);
    if (fd == -1){
        system_error_exit("read_mode (while opening the given file)\0", -1); // The file has not been opened yet
    }

    // Create the display
    ssize_t n_char = 0;
    line_t *curr = NULL, *start = NULL, *na_line = NULL;
    screen = newterm(NULL, stdout, stdin); 
    if (screen == NULL) ncurses_error_exit("There was an error in read mode (while initializing ncurses)\0", fd);

    set_term(screen);

    // Check the dimension of the terminal
    int rows = 0, cols = 0;
    int n_lines = (settings.n_lines == 0) ? 1 : settings.n_lines;       // The dimension of the new terminal should allow at least one line
    int line_size = (settings.line_size == 0) ? 2 : settings.line_size; // The dimension of the new terminal should allow at least two characters per line 
    getmaxyx(stdscr, rows, cols);

    if (((17 + n_lines) > rows) || ((MAX_F(14+line_size, 48)) > cols)) ncurses_error_exit("The window is not wide enough. Please change the LINES or LINESIZE setting or open the programe in a wider window\0", fd);

    // Set the n_lines and line_size values
    settings.n_lines = (settings.n_lines == 0) ? (rows - 17) : settings.n_lines;
    settings.line_size = (settings.line_size == 0) ? (cols - 14) : settings.line_size; 

    // Reading from the file
    na_line = c_line_t(settings, fd);
    start = c_line_t(settings, fd);
    
    if ((st_line != 0) && (jump_to_line(settings, st_line, na_line, fd) == (off_t)-1)) user_error_exit("read_mode (while jumping to the given line)\0", UNKNOWN, fd); // I need to check if this can happen
    na_line->next = start;
    start->prev = na_line;

    curr = start;

    for (int j=0; j < settings.n_lines && curr!=NULL; j++){
        ssize_t n_char = read_chunk(settings.line_size, fd, curr);
        
        if (n_char == -1){ // Read error
            system_error_exit("in read_mode (while reading the given file)\0", fd);
        } else if (curr->type == EOF_LINE){ // End of the file
            curr->next = NULL;
            break;
        }

        if (j < (settings.n_lines - 1)){
            curr->next = c_line_t(settings, fd);
            curr->next->prev = curr;
            curr = curr->next;
        } else {
            curr->next = NULL;
            curr = NULL;
        }
    }

    reset_line_t(na_line, settings);
    start->prev = NULL;

    /* profiling->*/
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    int old_curs = curs_set(0);
    refresh();

    // Setting the windows
    // Creating the windows for a better look
    windows[HEADER]= newwin(5, cols, 0, 0);
    windows[LPAD]= newwin(settings.n_lines+2, 6, 5, 0);
    windows[TEXT]= newwin(settings.n_lines+2, cols-12, 5, 6);
    windows[RPAD]= newwin(settings.n_lines+2, 6, 5, (cols-6));
    windows[FILENAME]= newwin(5, cols, (7+settings.n_lines), 0);
    windows[BLEFT]= newwin(6, cols/2, (12+settings.n_lines), 0);
    windows[BRIGHT]= newwin(6, cols - cols/2, (12+settings.n_lines), cols/2);

    for (int j = 0; j < 7; j++){
        if (windows[j] != NULL) continue;
        ncurses_error_exit("There was an error configuring the windows necessary for the programm\0", fd);
    }

    mvwprintw(windows[HEADER], 2, 4, "LWW developed by Gioele Carlani");
    mvwprintw(windows[BLEFT], 1, 4, "q or Q  to exit");
    mvwaddch(windows[BLEFT], 2, 4, ACS_DARROW);   // ↓
    mvwprintw(windows[BLEFT], 2, 5, " or s to scrolldown");
    mvwaddch(windows[BRIGHT], 1, 4, ACS_UARROW);  // ↑
    mvwprintw(windows[BRIGHT], 1, 5, " or w to scrollup");
    wattron(windows[FILENAME], A_REVERSE);
    mvwprintw(windows[FILENAME], 2, 4, "%s", filename);
    wattroff(windows[FILENAME], A_REVERSE);

    wborder(windows[FILENAME], ' ', ' ', '=', '=', '=', '=', '=', '='); // Separation on filename
    wborder(windows[HEADER], ' ', ' ', ' ', '=', ' ', ' ', '=', '='); // Separation on header

    wnoutrefresh(windows[HEADER]);
    wnoutrefresh(windows[FILENAME]);
    wnoutrefresh(windows[BLEFT]);
    wnoutrefresh(windows[BRIGHT]);

    doupdate();

    // Printing and reading user inputs
    curr = update(settings, start, fd, windows, screen);

    while (1){
        werase(windows[FILENAME]);
        wborder(windows[FILENAME], ' ', ' ', '=', '=', '=', '=', '=', '='); // Separation on filename
        wattron(windows[FILENAME], A_REVERSE);
        mvwprintw(windows[FILENAME], 2, 4, "%s", filename);
        wattroff(windows[FILENAME], A_REVERSE);

        int c = getch();

        switch (c){
            case 'q':
            case 'Q':
                #ifdef DEBUG
                fprintf(stderr, "[READ_MODE] Closing ncurses window\n");
                fflush(stderr);
                #endif
                for (int i = 0; i < 7; i++) {
                    if (windows[i] == NULL) continue;
                    delwin(windows[i]);
                    windows[i] = NULL;
                }
                
                if (screen != NULL){
                    endwin();
                    delscreen(screen);
                    screen = NULL;
                }

                dll_clear(start, na_line);
                start = NULL;
                na_line = NULL;
                // Closing the file
                if (close(fd) == -1){
                    system_error_exit("in read_mode (while trying to close the given file)\0", -1);
                }
                
                return i; // Exit the function

            case 's':
            case 'S':
            case KEY_DOWN: 

                if (curr->type == EOF_LINE) continue; // End of file reached

                if (curr->next == NULL){ // The next line has not been read yet
                    na_line->prev = curr;
                    curr->next = na_line;
                    int n_char = read_chunk(settings.line_size, fd, na_line);
                    if (n_char == -1) system_error_exit("in read_mode (while reading the given file)\0", fd);
                }
                
                // Move start and eliminate line before
                start = start->next;
                na_line = (start->prev != NULL)? start->prev : c_line_t(settings, fd);
                start->prev = NULL;

                reset_line_t(na_line, settings);

                // Display lines
                curr = update(settings, start, fd, windows, screen);

                break;

            case 'w':
            case 'W':
            case KEY_UP:
                if (start->chunk == 1) continue;

                if (start->prev == NULL){
                    na_line->next = start;
                    start->prev = na_line;
                    int n_char = read_chunk_ahead(settings.line_size, fd, na_line);
                    if (n_char == -1) system_error_exit("in read_mode (while reading the given file)\0", fd);
                }

                // Move start and display
                start = start->prev;
                curr = update(settings, start, fd, windows, screen);

                na_line = (curr->next != NULL)? curr->next : c_line_t(settings,fd); 
                curr->next = NULL;

                reset_line_t(na_line, settings);

                break;

            default: 
                wattron(windows[FILENAME], A_REVERSE);
                mvwprintw(windows[FILENAME], 2, 4, "Uknown key. Please press one of the key below.");
                wattroff(windows[FILENAME], A_REVERSE);
        }

        wnoutrefresh(windows[FILENAME]);
        doupdate();

    } 
    /*<-profiling */

    for (int i = 0; i < 7; i++) {
        if (windows[i] == NULL) continue;
        delwin(windows[i]);
        windows[i] = NULL;
    }
    
    if (screen != NULL){
        endwin();
        delscreen(screen);
        screen = NULL;
    }


    // Useless code (loke at the q switch option)
    dll_clear(start, na_line);
    start = NULL;
    na_line = NULL;
    // Closing the file
    if (close(fd) == -1){
        system_error_exit("in read_mode (while trying to close the given file)\0", -1);
    }

    return i;
}

ssize_t read_chunk(const int line_size, const int fd, line_t* line){                           // Read the file given as a parameter and cut it at the last space or put a "-" in the 
                                                                                               // last character if the word is bigger than the buffersize
    if (line->prev != NULL && line->prev->type == EOF_LINE) return 0; // The previous line is the last of the file
    ssize_t n_char = 0, char_read = 0;

    line->offset = (line->prev != NULL)? (line->prev->offset + line->prev->length) : 0;
    if (line->offset!=0 || line->prev->type==NL_END) line->offset = (line->prev->type == NO_END)? line->offset : line->offset + 1; // If the prev line ends with \n or space length doesn't count it
    line->chunk = (line->prev == NULL) ? 1 : ((line->prev->chunk) + 1);

    // I could use pread instead of the combination of lseek and read    
    if (lseek(fd, line->offset, SEEK_SET) == (off_t)-1) return -1;
    n_char = read(fd, line->line, (line_size + 1));
    if (n_char == -1) return -1;
    if (n_char == 0){
        line->type = EOF_LINE;
        line->length = 0;
        return 0;
    }

    ssize_t index = 0, last_space = 0;
    for (index; index < n_char; index++){
        if (line->line[(long int)(index)] == ' '){
            last_space = index;          // The index of the last space
        } else if (line->line[(long int)(index)] == '\n'){
            line->line[(long int)(index)] = '\0'; // The first '\n becomes the end of line
            break;
        }
    }

    if (index == n_char){ // Case with no \n

        if (n_char < (line_size + 1)){ // End of file reached
            line->length = n_char;
            line->type = SP_END;
            return n_char;
        }

        index--;
        if (last_space == 0) { // No space in the line
            line->line[(long int)(index-1)] = '-';
            line->line[(long int)(index)] = '\0';
            line->type = NO_END;
            index = index - 2;
            char_read = index + 1; 
        } else { // Last space found
            line->line[(long int)(last_space)] = '\0';
            line->type = SP_END;
            index = last_space;
            char_read = index; 
        }
    } else { // Line ending with \n
        line->type = NL_END;
        char_read = index;  
    }

    line->length = char_read;
    return char_read;
}

ssize_t read_chunk_ahead(const int line_size, const int fd, line_t* line){                                // Reads a line that is before one already read. Follow the format of 
                                                                                                          // the function above.
    ssize_t n_char = 0, char_read = 0;
    off_t offset = line->next->offset - (off_t)(line_size + 2);
    char buffer[line_size + 4];  // line + 1 character ahead + 1 after and \0
    memset(buffer, 0, (line_size + 4));
    line->chunk = line->next->chunk - 1; // Hopefully it does not go below zero

    if (offset < (off_t)0){
        if (lseek(fd, 0, SEEK_SET) == (off_t) -1) system_error_exit("read_mode (while reading the given file)\0", fd);
        n_char = read(fd, buffer, (size_t)(line_size + 2 + offset));
    } else {
        if (lseek(fd, offset, SEEK_SET) == (off_t) -1) system_error_exit("read_mode (while reading the given file)\0", fd);
        n_char = read(fd, buffer, (size_t)(line_size + 2));
    }

    if (n_char == -1) return -1;
    if (n_char == 0) {
        line->length = 0;
        line->type = EOF_LINE;
        line->line[0] = '\0';
        return 0;
    }

    if (buffer[(long int)(n_char - 1)] == ' ' || buffer[(long int)(n_char - 1)] == '\n'){ // The line has at least a space or \n previously
        ssize_t index = (n_char-2), // Skips the last character
                last_space = -1;
        for (; index >= 0; index--){
            if (buffer[(long int)index] == ' ') last_space = index;
            else if (buffer[(long int)index] == '\n') break;
        }

        if (offset < 0) last_space = -1;
        if (index == -1 && last_space != -1) index = last_space;

        char_read = n_char - index + (ssize_t)(-2); // Excludes the last and the first character
        if (char_read > line_size + 1) return -1;
        memcpy(line->line, (char*)(buffer + index + 1), (size_t)char_read);
        line->line[char_read] = '\0'; 
        line->length = char_read;
        line->offset = (offset < 0)? (index + 1) : (offset + index + 1);
        line->type = (buffer[(long int)(n_char - 1)] == ' ')? SP_END : NL_END; 
        
    } else { // The line is a single long word
        memcpy(line->line, (offset > 0)? (char*)(buffer + 3) : (char*)(buffer), (size_t)(line_size)); // Maybe I should not use it
        line->line[line_size - 1] = '-';
        line->line[line_size] = '\0';
        line->length = line_size - 1;
        line->offset = offset + 3;
        line->type = NO_END;
        char_read = line->length;
    }
    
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
    line->type = NO_TYPE;
    line->offset = 0;
    return line;
}

void reset_line_t(line_t* r_line, const setting_t settings){                                    // Reset the struct fields to the original value.
    r_line->prev = NULL;
    r_line->next = NULL;
    r_line->length = 0;
    r_line->chunk = 0;
    r_line->type = NO_TYPE;
    memset(r_line->line, 0, (settings.line_size + 1));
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

        if (curr == NULL) user_error_exit("READ_MODE\0", NO_LINES, fd);
        
        if (curr->type == EOF_LINE){
            wattron(windows[TEXT], A_REVERSE);
            mvwprintw(windows[TEXT], i, 1, "END OF FILE REACHED\0");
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

void dll_clear(line_t* start, line_t* na_line){                                        // Cleans the linked list holding the read text
    while (start->prev != NULL) start = start->prev;

    line_t* trash = NULL;
    while (start!=NULL){
        if (start->next != NULL) start->next->prev = NULL; // I eliminate the pointer to this block in the next block
        trash = start;
        start = start->next;
        s_free(trash->line); // I eliminate the line
        s_free(trash);
    }

    if (na_line!=NULL) {
        na_line->prev = NULL;
        na_line->next = NULL;
        s_free(na_line->line);
        s_free(na_line);
    }
}

off_t jump_to_line(const setting_t settings, const int line, line_t* na_line, int fd){                   // Saves in the offset, chunk, length and type of the line before the 
                                                                                                         // one to start reading.
    off_t offset = 0;
    int word_size = 0, line_size = 0, 
        chunk = 0, nl_lines = 0;
    const int buffsize = (settings.line_size)*line; // I allocate a buffer of (LINESIZE)*(line), hopefully the lines ending in /n are smaller than this value.
                                                    // probably I need to limit this dimension for memory consume reasons.                                               
    char* buffer = (char*)s_calloc(buffsize, sizeof(char), fd);
    while (nl_lines < line){
        ssize_t n_char = read(fd, buffer, buffsize);

        // checks on the read buffer
        if (n_char == -1) system_error_exit("read_mode (while jumping to the given line)\0", fd);
        else if (n_char == 0) user_error_exit("READ MODE\0", NE_LINES, fd);
        posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL);
        // dividing the buffer in lines
        for (ssize_t i = 0; i < n_char; i++){
            ssize_t j = i; // Start of the word
            for (; ((i < n_char && buffer[(long int)(i)]!=' ' && buffer[(long int)(i)]!='\n')); i++)offset++; // Last unread value
            offset++; // I consider also the space and \n characters
            word_size = (int)(i -j)%(settings.line_size - 1); // Dimension of the last word
            chunk += (int)(i-j)/(settings.line_size -1); // Chunk read

            if (n_char == i) continue;
            
            switch(buffer[(long int)(i)]){
                case ' ':
                    if ((line_size + word_size) > settings.line_size){ // If the line is bigger then the line_size value
                        chunk++;
                        line_size = word_size + 1;
                    } else {
                        line_size += word_size + 1; // +1 for the space 
                    }
                    word_size = 0;
                    break;
                case '\n': // Line ending with \n, I update the values of chunk and nl_lines
                    chunk++;
                    nl_lines++;
                    if (nl_lines >= line){ // Exit point we have found the last \n ending line before start reading
                        posix_fadvise(fd, offset, 0, POSIX_FADV_NORMAL);
                        s_free(buffer);
                        na_line->chunk = chunk;
                        na_line->length = (line_size + word_size);
                        na_line->offset = offset - na_line->length - 1; // Last \n should not be counted
                        na_line->type = NL_END;
                        return offset;
                    }
                    line_size = 0;
                    word_size = 0;
                    break;
                //default: 
                //    word_size++;
                //    if (word_size >= settings.line_size){
                //        chunk++;
                //        line_size = 0;
                //        word_size = 1; // The last character goes in the next line
                //    }
                //    break;           
            }
        }
    }

    s_free(buffer);
    return -1; // Technically it shouldn't be able to reach this part of code 
}