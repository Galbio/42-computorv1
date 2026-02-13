#include "computer.h"

int	compute_power(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (right->element_type != INTEGER) {
		printf("Error: power operator's exponent must be an integer\n");
		return (-1);
	}

	if (left->element_type == VARIABLE)
		return (0);

	if (left->element_type == INTEGER)
		left->num = my_pow(left->num, right->num);
	else if (left->element_type == FLOAT)
		left->real = my_fpow(left->real, right->num);

	delete_nodes(middle, 2, -1);
	return (2);
}
