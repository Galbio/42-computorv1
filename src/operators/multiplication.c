#include "computer.h"

int	compute_multiplication(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (right->element_type == VARIABLE || left->element_type == VARIABLE)
		return (0);

	if (right->element_type == FLOAT && left->element_type == INTEGER) {
		left->element_type = FLOAT;
		left->real = (double)left->num;
	}

	if (left->element_type == INTEGER)
		left->num *= right->num;
	else if (right->element_type == INTEGER)
		left->real *= right->num;
	else
		left->real *= right->real;

	delete_nodes(middle, 2, -1);
	return (2);
}
