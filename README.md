# Simple Shell

A simple UNIX command line interpreter written in C, built as part of the Holberton School curriculum.

`hsh` reads commands from the user or from a file/pipe, finds the program to run, and executes it in a child process, just like `/bin/sh`.

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

Run the shell and type commands at the prompt:

```
$ ./hsh
$ /bin/ls
AUTHORS  README.md  builtins.c  execute.c  getline.c  main.c  path.c  shell.h  split.c
$ ls -l /tmp
total 0
$ exit
$
```

### Non-interactive mode

Pipe commands into the shell. No prompt is printed:

```
$ echo "/bin/ls" | ./hsh
AUTHORS  README.md  builtins.c  execute.c  getline.c  main.c  path.c  shell.h  split.c
$ cat commands.txt | ./hsh
```

## Features

- Displays a prompt (`$ `) in interactive mode and waits for a command
- Runs commands with a full path (`/bin/ls`) or by name (`ls`) using the `PATH`
- Handles commands with arguments (`ls -l /tmp`)
- Does not call `fork` if the command does not exist
- Handles the end of file condition (`Ctrl+D`)
- Uses its own `_getline` function, which reads 1024 bytes at a time to limit calls to `read`
- Skips empty lines and lines that contain only spaces
- Built-in commands:
  - `exit`: exits the shell
  - `env`: prints the current environment
- Returns the exit status of the last command (for example `127` when a command is not found)

## Error output

Errors use the same format as `sh`, with the program name taken from `argv[0]`:

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
$ echo $?
127
```

## Files

| File | Description |
|------|-------------|
| `shell.h` | Header file: includes, `environ` and all function prototypes |
| `main.c` | Main loop: prompt, reading input with `_getline`, counting lines, calling the other parts |
| `getline.c` | `_getline` reads one line using a static buffer, `grow_line` doubles the line buffer when it is full |
| `split.c` | `split_line` splits a line into words, `free_args` frees the array |
| `execute.c` | `execute_cmd` finds the command, forks and runs it with `execve`; `print_not_found` prints the error message |
| `path.c` | `_getenv` reads an environment variable, `find_path` searches the `PATH` for a command |
| `builtins.c` | `handle_builtin` handles `exit` and `env`, `print_env` prints the environment |
| `man_1_simple_shell` | Manual page for the shell |
| `AUTHORS` | List of contributors |

## How it works

1. Print the prompt (only in interactive mode)
2. Read a line with `_getline` (exit on `Ctrl+D`)
3. Split the line into words with `strtok`
4. If the command is a built-in (`exit`, `env`), run it directly
5. Otherwise, search for the command in the `PATH`
6. If it is not found, print an error and go back to step 1
7. `fork` a child process, run the command with `execve`, and `wait` for it in the parent
8. Go back to step 1

## Manual page

```bash
man ./man_1_simple_shell
```

## Authors

- Noura Alomair
- Shaden Alotaibi
