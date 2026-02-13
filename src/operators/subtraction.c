#include "computer.h"

int	compute_subtraction(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (right->element_type == VARIABLE || left->element_type == VARIABLE)
		return (0);

	if (right->element_type == INTEGER && left->element_type == INTEGER) {
		left->num -= right->num;
		delete_nodes(middle, 2, -1);
		return (2);
	}

	if (left->element_type == INTEGER)
		left->real = (double)left->num;

	if (right->element_type == INTEGER)
		right->real = (double)right->num;

	left->element_type = FLOAT;
	left->real -= right->real;
	delete_nodes(middle, 2, -1);
	return (2);
}
