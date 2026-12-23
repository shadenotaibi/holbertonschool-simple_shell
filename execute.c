#include "shell.h"

/**
 * execute_cmd - forks and runs a command
 * @args: array of command and arguments
 * @prog_name: The name of the program
 * @count: The count of commands executed
 * Return: exit status of the command
 */
int execute_cmd(char **args, char *prog_name, int count)
{
	pid_t pid;
	int status;
	char *cmd_path;

	cmd_path = find_path(args[0]);

	if (cmd_path == NULL)
	{
		print_not_found(prog_name, count, args[0]);
		return (127);
	}

	pid = fork();

	if (pid == -1)
	{
		perror(prog_name);
		free(cmd_path);
		return (1);
	}

	if (pid == 0)
	{
		if (execve(cmd_path, args, environ) == -1)
		{
			perror(prog_name);
			exit(1);
		}
	}
	else
	{
		wait(&status);
		free(cmd_path);
		return (WEXITSTATUS(status));
	}

	return (0);
}

/**
 * print_not_found - prints an error message when a command is not found
 * @prog_name: The name of the program
 * @count: The count of commands executed
 * @cmd: The command that was not found
 */
void print_not_found(char *prog_name, int count, char *cmd)
{
	fprintf(stderr, "%s: %d: %s: not found\n", prog_name, count, cmd);
}
