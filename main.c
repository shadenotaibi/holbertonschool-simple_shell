#include "shell.h"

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
	char **args;
	int status = 0;

	(void)argc; /* Unused parameter */

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "$ ", 2);

		read = getline(&line, &len, stdin);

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

		args = split_line(line);

		if (args == NULL || args[0] == NULL)
		{
			free_args(args);
			continue;
		}

		if (handle_builtin(line, args) == 1)
		{
			free_args(args);
			continue;
		}

		status = execute_cmd(args, argv[0], count);

		free_args(args);
	}

	free(line);
	return (0);
}