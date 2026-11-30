# LWW – Light-Weight Writer

A small command-line text editor written in C, built as a hands-on playground for **Linux / Unix system calls**.

> ⚠️ **Work in progress (v0.0.0).** At the moment LWW can only **read** and display text files and manage its own settings. The editing part (modifying and creating files) is not implemented yet.

The long-term goal is a simple, lightweight alternative to `nano` or `vim`. The short-term goal is to learn and experiment with low-level file I/O without relying on the C standard library's buffered streams (`fopen`, `fgets`, ...).

---

## Features

- 📖 **Read mode**: view a text file in a curses-based interface, scrolling up and down.
- ✂️ **Soft word wrap**: lines are cut at the last space that fits the line width; words longer than a line are split with a trailing `-`.
- 🪶 **Lazy loading**: only the lines needed on screen are kept in memory (a sliding window over a doubly linked list). The file is read on demand with `lseek` + `read`, so even large files open instantly.
- ⚙️ **Persistent settings** stored in a plain-text config file and editable from the command line.
- 🧹 **Safe exit module**: every allocation is tracked in a "garbage" stack and freed on exit, and errors are reported with consistent messages.

---

## System calls and APIs used

| Call | Where / why |
|------|-------------|
| `open` | open the input file and the config file (`O_RDONLY`, `O_WRONLY \| O_CREAT \| O_TRUNC`) |
| `read` | read chunks of text from the file and the config |
| `lseek` | random access to the file (`SEEK_SET`, `SEEK_CUR`), used to jump to the start of each displayed line and to scroll backwards |
| `dprintf` / `write` path | write the config file directly on a file descriptor |
| `close` | close file descriptors, with error checking |
| `exit` | centralised, clean termination through `s_exit` |
| `errno` / `strerror` | system error reporting |
| `posix_fadvise` | advise the kernel that the file be read in sequencial order (`POSIX_ADVISE_SEQUENTIAL`) and back to normal mode (`POSIX_ADVISE_NORMAL`)|
| **ncurses** | terminal UI (`newterm`, `newwin`, `getch`, ...) |

---

## Requirements

- A Linux or other Unix-like system
- `gcc` and `make`
- The ncurses development library
  - Debian / Ubuntu: `sudo apt install libncurses-dev`
  - Fedora: `sudo dnf install ncurses-devel`
  - macOS (Homebrew): `brew install ncurses`
- AddressSanitizer support in your compiler (included in standard `gcc` on Linux), because the default build enables it

---

## Building

The project is built with the provided `Makefile`:

```bash
make          # builds the ./lww executable (objects go in build/)
make clean    # removes build/ and the executable
```

### Default build = debug build

The default `CFLAGS` and `DFLAGS` in the Makefile are meant for development:

```make
CFLAGS = -g3 -DEVAL -std=gnu11 -O0 
DFLAGS = -fsanitize=address -D DEBUG
```

This means that the default binary:

- has debug symbols and no optimisation (`-g3 -O0`);
- is instrumented with **AddressSanitizer** (`-fsanitize=address`) to catch memory errors;
- is compiled with `-D DEBUG`, so it prints extra `[MAIN]`, `[GARBAGE]`, `[SAFE_CLOSE]` and `[READ_MODE]` messages, and the read-mode window shows an extra column with the length of each line.

For a quieter, faster build, override the flags from the command line:

```bash
make clean
make CFLAGS="-std=gnu11 -O2 -Wall" DFLAGS=""
```

or modify the make file:

```make
CFLAGS = -g3 -DEVAL -std=gnu11 -O2
#DFLAGS = -fsanitize=address -D DEBUG 
```

### Before the first run

The program reads and writes its settings in `config/config.txt`, relative to the **current working directory**. Run it from the root of the repository and make sure the `config/` folder exists:

```bash
mkdir -p config
```

---

## Usage

```text
./lww [OPTIONS]
```

| Option | Description |
|--------|-------------|
| `-h`, `--help` | Print the help message. |
| `-r <filename> [from <line>]`<br>`--read <filename> [from <line>]` | Open an **existing** file in read-only mode. With `from <line>` the file is displayed starting from the given line (an error is shown if the file has fewer lines). |
| `-s <ATTRIBUTE> <VALUE> ...`<br>`--setting <ATTRIBUTE> <VALUE> ...` | Change one or more settings and save them in the config file. |

### Examples

```bash
# Show the help
./lww --help

# Read a file
./lww -r notes.txt

# Read a file starting from line 40
./lww -r notes.txt from 40

# Show 20 lines at a time, 80 characters wide
./lww -s LINES 20 LINESIZE 80

# Change a setting and then immediately read a file
./lww -s LINES 15 -r notes.txt
```

---

## Controls (read mode)

| Key | Action |
|-----|--------|
| `s`, `S`, `↓` | Scroll down |
| `w`, `W`, `↑` | Scroll up |
| `q`, `Q` | Quit read mode |

---

## Settings

Settings are saved in `config/config.txt`, one `ATTRIBUTE VALUE` pair per line (order doesn't mater, and if values are reapeted only the last one is taken as valid):

```text
LINES 0
INLINE 0
LINESIZE 0
WRITEBUFFER 0
```

| Attribute | Values | Description |
|-----------|--------|-------------|
| `LINES` | integer ≥ 0 | Number of lines displayed at once. `0` = adapt automatically to the terminal height. |
| `LINESIZE` | integer ≥ 2 (or `0`) | Number of characters per line. `0` = adapt automatically to the terminal width. |
| `INLINE` | `True`/`1` or `False`/`0` | Whether lines should be saved with a `\n` character. Parsed and stored already, but it will only take effect once the editing mode exists. |
| `WRITEBUFFER` | integer ≥ (`LINES` * `LINESIZE`) or `0` | The number of character that are stored in memory before writing to file in write mode. `0` = adapt automatically to (`3` * `LINESIZE` * `LINES`). |

If the config file does not exist, it is created with all values set to `0`.

**Minimum terminal size:** the window needs at least `17 + LINES` rows and `max(14 + LINESIZE, 48)` columns. If the terminal is too small, the program exits with an error suggesting a wider window or different settings.

---

## Project structure

```text
.
├── Makefile
├── TODO
├── src/
│   ├── main.c              # entry point: loads the config, parses the arguments
│   ├── help.c / help.h     # -h / --help message
│   ├── setting.c / .h      # -s / --setting, config file reading and writing
│   ├── read_mode.c / .h    # -r / --read, ncurses viewer and chunked file reading
│   ├── write_mode.c / .h   # -w / --write, still in progress
│   └── safe_close/
│       ├── safe_close.c/.h # safe exit + centralised error handling
│       └── garbage.c/.h    # stack of allocated pointers (s_malloc, s_calloc, s_realloc, s_free)
├── build/                  # object files (generated by make)
└── config/
    └── config.txt          # created automatically
```

### How read mode works (short version)

1. The file is opened with `open(2)`.
2. Each screen line is a node (`line_t`) of a doubly linked list holding the text, its byte offset in the file, its chunk (line) number and how it ended (`\n`, space, split word or end of file).
3. Scrolling down reads the next chunk with `lseek` + `read` from the offset where the previous line ended; scrolling up uses `read_chunk_ahead`, which reads *backwards* from the offset of the first visible line.
4. Nodes that leave the screen are recycled, so memory usage depends only on `LINES` and `LINESIZE`, not on the file size.

### Memory management

All allocations go through `s_malloc`, `s_calloc` and `s_realloc`, which register the pointers in a garbage stack. `s_exit` frees everything that is left, and the `*_error_exit` functions close the ncurses windows and the open file descriptor before exiting. Exit codes follow the convention `0`/non-negative for success and `-1` for errors.

---

## Roadmap

Done:

- [x] Command-line argument parsing
- [x] Persistent settings
- [x] Read mode with scrolling
- [x] Safe memory and error handling
- [x] README
- [x] Improved performances for the from option 

Planned (see also [`TODO`](TODO)):

- [ ] **Read mode**
  - [ ] Adjust the asymmetry of the lazy allocation algortithms
  - [ ] Change the doubly linked list to a slinding window with an array of struct
  - [ ] Text selection and copy
  - [ ] Mouse support
  - [ ] Improve the use of ncurses (and check how much memory it takes)
- [ ] **Write / create mode**
  - [ ] Build on the functions already written in `read_mode.c` (insert / delete text)
  - [ ] Save and create files (`write`, `ftruncate`, ...)
  - [ ] Use of the `INLINE` setting

---

## Author

Developed by **Gioele Carlani**.

## License

This project is licensed under the MIT License. See the LICENSE file for details.
