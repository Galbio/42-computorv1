#include "computer.h"

static unsigned int	get_group_size(formula_node_t *start)
{
	unsigned int ret = 0;

	while (start[ret].element_type) {
		if (start[ret].element_type == OPERATOR &&
			is_operator(start[ret].symbol) == BREAK_GROUP)
			break ;
		++ret;
	}
	return (ret);
}

void	update_poly_coef(formula_node_t *start, size_t *i,
		int is_multiplying, unknown_var_t *holder)
{
	double cur_value;

	int index = *i;
	if (start[index].element_type == INTEGER)
		cur_value = (double)start[index].num;
	else {
		holder->coef_is_double = 1;
		cur_value = start[index].real;
	}

	if (start[index + 1].element_type && start[index + 1].symbol == '^') {
		cur_value = my_fpow(cur_value, start[index + 2].num);
		*i += 2;
	}
	if (is_multiplying == 1)
		holder->double_coef *= cur_value;
	else {
		if (!holder->coef_is_double &&
			(int)holder->double_coef % (int)cur_value)
			holder->coef_is_double = 1;
		holder->double_coef /= cur_value;
	}
}

int	get_group_polynomial(formula_node_t *start, unsigned int size,
		unknown_var_t *holder)
{
	int	cur_poly = 0;
	size_t i = 0;
	int	seeing_var = 0;
	int last_op = 0;
	int	is_multiplying = 1;

	*holder = (unknown_var_t){NULL, 0, 0, 1, 1.0};
	while (i < size) {
		if (seeing_var && last_op == '^') {
			cur_poly += start[i].num * is_multiplying;
			seeing_var = 0;
		}
		else if (i & 1) {
			last_op = start[i].symbol;
			if (last_op == '*')
				is_multiplying = 1;
			else if (last_op == '/')
				is_multiplying = -1;
		}
		else if (start[i].element_type == VARIABLE)
			seeing_var = 1;
		else {
			update_poly_coef(start, &i, is_multiplying, holder);
		}
		++i;
	}
	holder->degree = cur_poly;
	return (cur_poly);
}

unknown_var_t *group_polynomial(formula_node_t *elements)
{
	unknown_var_t *polynomial = malloc(sizeof(unknown_var_t));
	int	highest_poly = -1;
	int	cur_sign = '+';
	size_t i = 0;

	unknown_var_t temp;
	while (elements[i].element_type) {
		unsigned int group_size = get_group_size(elements + i);

		int group_poly = get_group_polynomial(elements + i, group_size, &temp);
		if (group_poly > highest_poly) {
			polynomial = realloc(polynomial, sizeof(unknown_var_t) * (group_poly + 2));
			if (!polynomial)
				exit(0);
			for (int i = highest_poly + 1; i <= group_poly; i++) {
				polynomial[i] = (unknown_var_t){NULL, i, 0, 0, 0.0};
			}
			polynomial[group_poly + 1] = (unknown_var_t){NULL, -1, 0, 0, 0.0};
			highest_poly = group_poly;
		}

		if (cur_sign == '-')
			temp.double_coef = -temp.double_coef;

		polynomial[group_poly].coef_is_double |= temp.coef_is_double;
		polynomial[group_poly].double_coef += temp.double_coef;
		if (elements[i + group_size].element_type == 0)
			break ;

		cur_sign = elements[i + group_size].symbol;
		i += group_size + 1;
	}
	for (int i = 0; i <= highest_poly; i++)
		polynomial[i].int_coef = (int)polynomial[i].double_coef;
	return (polynomial);
}
