#include <stdlib.h>

double my_fabs(double n)
{
	if (n >= 0.0)
		return (n);
	return (-n);
}

double	my_sqrt(double nb)
{
	double x = nb;
	double last;

	while (1) {
		last = x;
		x = (x + nb / x) / 2;
		if (my_fabs(x - last) < 0.0001)
			break ;
	}
	return (x);
}
