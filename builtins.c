#include "shell.h"
#include <unistd.h>
#include <string.h>

/**
 * print_env - Prints the environment variables.
 *
 * Return: void
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
	}
}

/**
 * handle_builtin - Handles built-in commands.
 * @line: The input line.
 * @args: The arguments array.
 * @status: A pointer to the status variable.
 *
 * Return: 1 if a built-in command was handled, 0 otherwise.
 */
int handle_builtin(char *line, char **args, int *status)
{
	if (strcmp(args[0], "exit") == 0)
	{
		free_args(args);
		free(line);
		exit(*status);
	}
	else if (strcmp(args[0], "env") == 0)
	{
		print_env();
		*status = 0;
		return (1);
	}
	return (0);
}
