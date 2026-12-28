#include "shell.h"

/**
 * run_line - processes a line and runs the command or built-in
 * @line: The input line to process.
 * @prog_name: The name of the program.
 * @count: The count of commands executed.
 * @status: The exit status of the last executed command.
 * Return: The exit status of the last executed command.
 */
int run_line(char *line, char *prog_name, int count, int status)
{
	char **args;

	args = split_line(line);

	if (args == NULL || args[0] == NULL)
	{
		free_args(args);
		return (status);
	}

	if (handle_builtin(line, args, &status) == 1)
	{
		free_args(args);
		return (status);
	}

	status = execute_cmd(args, prog_name, count);

	free_args(args);

	return (status);
}

/**
 * main - entry point of the simple shell
 * @argc: argument count
 * @argv: argument vector
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	int count = 0;
	int status = 0;

	(void)argc; /* Unused parameter */

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "$ ", 2);

		read = _getline(&line, &len, STDIN_FILENO);

		if (read == -1)
		{
			free(line);
			exit(status);
		}

		count++;

		if (line[read - 1] == '\n')
			line[read - 1] = '\0';

		if (line[0] == '\0')
			continue;

		status = run_line(line, argv[0], count, status);
	}

	free(line);
	return (0);
}
