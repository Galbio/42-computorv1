#include "computer.h"

static int	parse_number_element(char *number_str, formula_node_t *element)
{
	int	number_type = INTEGER;
	int i = 0;

	while (isdigit(number_str[i]))
		++i;
	if (number_str[i] == '.') {
		number_type = FLOAT;
		++i;
		while (isdigit(number_str[i]))
			++i;
	}
	element->element_type = number_type;
	if (number_type == INTEGER)
		element->num = atoi(number_str);
	else
		element->real = atof(number_str);
	return (i);
}

static int add_variable(char *str, formula_node_t *node)
{
	size_t name_len = 0;

	while (isalpha(str[name_len]))
		name_len++;

	if (name_len == 0) {
		printf("Invalid variable character `%c'\n", *str);
		return (0);
	}
	node->element_type = NAME;
	node->str = my_strndup(str, name_len);
	return (name_len);
}

formula_node_t	*lexe_formula(char *formula)
{
	formula_node_t	*dest = malloc(sizeof(formula_node_t) * (FORMULA_LIMIT + 1));
	size_t i = 0;
	unsigned int array_size = 0;

	dest[FORMULA_LIMIT].element_type = 0;
	while (formula[i]) {
		if (formula[i] == ' ')
			++i;
		else if (is_operator(formula[i]))
			formula_assign_symbol(dest + array_size++, OPERATOR, formula[i++]);
		else if (formula[i] == '(' || formula[i] == ')')
			formula_assign_symbol(dest + array_size++, PARENTHESIS, formula[i++]);
		else if (isdigit(formula[i]) || formula[i] == '.') {
			int nb_len = parse_number_element(formula + i, &dest[array_size]);

			++array_size;
			if (nb_len == -1)
				exit(2);
			i += nb_len;
		}
		else {
			int name_len = add_variable(formula + i, dest + array_size++);
			if (name_len == 0) {
				free(dest);
				return (NULL);
			}
			i += name_len;
		}
	}
	dest[array_size].element_type = 0;
	return (dest);
}
