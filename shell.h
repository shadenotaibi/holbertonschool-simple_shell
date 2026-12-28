#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

char **split_line(char *line);
void free_args(char **args);
int execute_cmd(char **args, char *prog_name, int count);
void print_not_found(char *prog_name, int count, char *cmd);
void print_env(void);
void exit_shell(char *line, char **args);
int handle_builtin(char *line, char **args, int *status);
char *find_path(char *cmd);
int run_line(char *line, char *prog_name, int count, int status);
int grow_line(char **lineptr, size_t *n, size_t used);
ssize_t _getline(char **lineptr, size_t *n, int fd);

#endif
