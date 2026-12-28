#include "shell.h"

/**
 * grow_line - doubles the size of the line buffer
 * @lineptr: address of the line buffer
 * @n: address of the line buffer size
 * @used: number of bytes already in the line
 *
 * Return: 0 on success, or -1 if malloc fails
 */
int grow_line(char **lineptr, size_t *n, size_t used)
{
	char *bigger;

	bigger = malloc(*n * 2);
	if (bigger == NULL)
	{
		return (-1);
	}
	memcpy((bigger), *lineptr, used);
	free(*lineptr);
	*lineptr = bigger;
	*n = *n * 2;
	return (0);
}

/**
 * _getline - reads one line from a file descriptor
 * @lineptr: address of the line buffer
 * @n: address of the line buffer size
 * @fd: file descriptor to read from
 *
 * Return: number of bytes read, or -1 on end of file or error
 */
ssize_t _getline(char **lineptr, size_t *n, int fd)
{
	static char buf[1024];
	static int len, pos;
	size_t used = 0;

	if (*lineptr == NULL)
	{
		*lineptr = malloc(128);
		*n = 128;
	}
	if (*lineptr == NULL)
		return (-1);
	while (1)
	{
		if (pos >= len)
		{
			pos = 0;
			len = read(fd, buf, sizeof(buf));
			if (len <= 0)
			{
				len = 0;
				break;
			}
		}
		if (used + 1 >= *n && grow_line(lineptr, n, used) == -1)
			return (-1);
		(*lineptr)[used] = buf[pos];
		used++;
		pos++;
		if ((*lineptr)[used - 1] == '\n')
			break;
	}
	if (used == 0)
		return (-1);
	(*lineptr)[used] = '\0';
	return (used);
}
