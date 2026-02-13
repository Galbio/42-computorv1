#define BREAK_GROUP	2

int	is_operator(char c)
{
	if (c == '+' || c == '-' || c == '=')
	   return (BREAK_GROUP); // doesn't break an element group
	return (c == '*' || c == '/' || c == '%' || c == '^');
}

double fmin(double a, double b)
{
	if (a >= b)
		return (b);
	return (a);
}

double fmax(double a, double b)
{
	if (a >= b)
		return (a);
	return (b);
}
