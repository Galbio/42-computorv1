#include "computer.h"

char *my_strdup(char *src)
{
	char *dest;
	int i = 0;

	while (src[i])
		++i;

	dest = malloc(sizeof(char) * (i + 1));
	if (!dest)
		return (NULL);

	dest[i] = 0;
	while (--i >= 0)
		dest[i] = src[i];
	return (dest);
}

char *my_strndup(char *src, unsigned int size)
{
	char *dest;
	int i = -1;
	int n = (int)size;

	dest = malloc(sizeof(char) * (n + 1));
	if (!dest)
		return (NULL);

	while (++i < n)
		dest[i] = src[i];

	dest[n] = 0;
	return (dest);
}

void lower_str(char *src)
{
	int i = -1;

	while (src[++i])
		src[i] = tolower(src[i]);
}
