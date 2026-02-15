#include "computer.h"

static void	add_negative_numbers(formula_node_t *dest,
		size_t *new_array_index, formula_node_t *src)
{
	if (src->element_type == INTEGER)
		src->num = -src->num;
	else if (src->element_type == FLOAT)
		src->real = -src->real;
	else {
		dest[*new_array_index].element_type = INTEGER;
		dest[*new_array_index].num = -1;
		dest[*new_array_index + 1].element_type = OPERATOR;
		dest[*new_array_index + 1].symbol = '*';
		*new_array_index += 2;
	}
}

static void	handle_operators(formula_node_t *elements, size_t *i,
		formula_node_t *dest, size_t *new_array_index)
{
	if (*i != 0 || is_operator(elements[*i].symbol) != BREAK_GROUP) {
		dest[(*new_array_index)++] = elements[(*i)++];
	}
	int sign = 1;
	while (elements[*i].element_type == OPERATOR) {

		if (elements[*i].symbol != '-' &&
			elements[*i].symbol != '+')
			break ;

		if (elements[*i].symbol == '-')
			sign = -sign;
		++(*i);
	}
	if (sign == -1)
		add_negative_numbers(dest, new_array_index, &elements[*i]);
}

void	add_name(formula_node_t *elements,
		formula_node_t *dest, size_t *array_index)
{
	char *name = elements->str;

	variable_t *var = get_var(name, 0);
	if (var) {
		free(name);
		dest[*array_index].element_type = KNOWN_VAR;
		dest[(*array_index)++].known_var = var;
		return ;
	}
	dest[*array_index].element_type = VARIABLE;
	dest[(*array_index)++].variable = (unknown_var_t){elements->str, 1, 0, 1, 1.0};
	if (!(elements[1].element_type == OPERATOR &&
			elements[1].symbol == '^')) {
		formula_assign_symbol(dest + *array_index, OPERATOR, '^');
		formula_assign_int(dest + *array_index + 1, 1);
		*array_index += 2;
	}
}

formula_node_t	**parse_elements(formula_node_t *elements)
{
	formula_node_t	**dest = malloc(sizeof(formula_node_t *) * 2);
	size_t array_size = 0;
	size_t dest_index = 0;
	size_t cur_array_index = 0;
	size_t i = 0;

	dest[0] = malloc(sizeof(formula_node_t) * (FORMULA_LIMIT + 1));
	while (elements[array_size].element_type)
		++array_size;

	while (i < array_size) {
		if (elements[i].element_type == PARENTHESIS) {
			int par_len = get_parenthesis_len(elements + i);
			if (par_len == -1)
				return (dest);
			for (int j = 0; j < par_len; j++)
				dest[dest_index][cur_array_index++] = elements[i + j];
			i += par_len;
		}
		if (elements[i].element_type == OPERATOR && elements[i].symbol == '=') {
			dest[dest_index++][cur_array_index].element_type = 0;
			dest = realloc(dest, sizeof(formula_node_t *) * (dest_index + 2));
			dest[dest_index] = malloc(sizeof(formula_node_t) * (FORMULA_LIMIT + 1));
			cur_array_index = 0;
			++i;
		}
		if (elements[i].element_type == OPERATOR) {
			handle_operators(elements, &i, dest[dest_index], &cur_array_index);
		}
		else if (elements[i].element_type == NAME) {
			add_name(elements + i++, dest[dest_index], &cur_array_index);
		}
		else if (elements[i].element_type == PARENTHESIS) {
			dest[dest_index][cur_array_index++] = elements[i];
			if (elements[i].symbol == ')' &&
				elements[i + 1].element_type && elements[i + 1].element_type != OPERATOR)
				formula_assign_symbol(dest[dest_index] + cur_array_index++, OPERATOR, '*');
			++i;
		}
		else {
			dest[dest_index][cur_array_index++] = elements[i];
			if (!node_is_number(elements + i++)) {
				continue ;
			}
			if ((elements[i].element_type == PARENTHESIS && elements[i].symbol == '(') ||
				elements[i].element_type == NAME)
				formula_assign_symbol(dest[dest_index] + cur_array_index++, OPERATOR, '*');
		}
	}
	dest[dest_index][cur_array_index].element_type = 0;
	dest[dest_index + 1] = NULL;
	return (dest);
}
