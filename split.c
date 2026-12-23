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