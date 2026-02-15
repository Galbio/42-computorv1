#include "computer.h"

static int power_variable(formula_node_t *left,
		formula_node_t *middle, formula_node_t *right)
{
	left->variable.degree = right->num;
	if (left->variable.degree == 0) {
		left->element_type = INTEGER;
		left->num = 1;
	}
	else if (left->element_type == COMPLEX) {
		int degree = abs(left->variable.degree);
		if (!(degree % 4)) {
			left->element_type = INTEGER;
			left->num = 1;
		}
		else if (!(degree % 2)) {
			left->element_type = INTEGER;
			left->num = -1;
		}
	}
	delete_nodes(middle, 2, -1);
	return (2);
}

int	compute_power(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (right->element_type != INTEGER) {
		printf("Error: power operator's exponent must be an integer\n");
		return (-1);
	}

	if (left->element_type == VARIABLE || left->element_type == COMPLEX)
		return (power_variable(left, middle, right));

	if (right->num < 0 && left->element_type == INTEGER) {
		left->element_type = FLOAT;
		left->real = (double)left->num;
	}

	if (left->element_type == FLOAT)
		left->real = my_fpow(left->real, right->num);
	else if (left->element_type == INTEGER)
		left->num = my_pow(left->num, right->num);

	delete_nodes(middle, 2, -1);
	return (2);
}
