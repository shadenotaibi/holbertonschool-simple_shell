#include "shell.h"
#include <string.h>

/**
 * _getenv - Gets the value of an environment variable.
 * @name: The name of the environment variable.
 *
 * Return: The value of the environment variable, or NULL if not found.
 */
char *_getenv(const char *name)
{
	int i;
	size_t name_len = strlen(name);

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, name_len) == 0 &&
			environ[i][name_len] == '=')
			return (environ[i] + name_len + 1);
	}
	return (NULL);
}

/**
 * find_path - Finds the full path of a command.
 * @cmd: The command to find.
 *
 * Return: The full path of the command, or NULL if not found.
 */
char *find_path(char *cmd)
{
	if (strchr(cmd, '/') != NULL)
	{
		if (access(cmd, X_OK) == 0)
			return (strdup(cmd));
	}
	return (NULL);
}
