int my_pow(int nb, int exp)
{
	int base_nb = nb;

	if (!exp)
		return (1);
	for (int i = 1; i < exp; i++)
		nb *= base_nb;
	if (base_nb < 0 && !(exp & 1))
		nb = -nb;
	return (nb);
}

double my_fpow(double nb, int exp)
{
	double base_nb = nb;

	if (!exp)
		return (1);
	for (int i = 1; i < exp; i++)
		nb *= base_nb;
	if (base_nb < 0 && !(exp & 1))
		nb = -nb;
	return (nb);
}
