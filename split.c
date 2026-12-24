#include "shell.h"

/**
 * free_args - Frees the memory allocated for an array of strings.
 *
 * @args: The array of strings to free.
 */
void free_args(char **args)
{
	if (!args)
		return;

	free(args);
}

/**
 * split_line - Splits a line into an array of strings (tokens).
 *
 * @line: The line to split.
 *
 * Return: A pointer to the array of strings (tokens).
 */
char **split_line(char *line)
{
	int i = 0;
	int count = 0;
	char **args;
	char *token;

	while (line[i] != '\0')
	{
		if (line[i] != ' ' && line[i] != '\t' &&
		    (i == 0 || line[i - 1] == ' ' || line[i - 1] == '\t'))
			count++;

		i++;
	}

	args = malloc(sizeof(char *) * (count + 1));
	if (args == NULL)
		return (NULL);

	i = 0;

	token = strtok(line, " \t\n");

	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}

	args[i] = NULL;

	return (args);
}
