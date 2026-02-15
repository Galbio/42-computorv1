#include "computer.h"

void	free_polys(unknown_var_t **polys)
{
	int i = -1;
	while (polys[++i])
		free(polys[i]);
	free(polys);
}
