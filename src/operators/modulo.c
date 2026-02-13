#include "computer.h"

int	compute_modulo(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (right->num == 0) {
		printf("Error: attempt to module by 0\n");
		return (-1);
	}

	if (right->element_type == VARIABLE || left->element_type == VARIABLE) {
		printf("Error: modulo a variable isn't supported\n");
		return (-1);
	}

	if (right->element_type == INTEGER && left->element_type == INTEGER) {
		if (left->num < 0 || right->num < 0) {
			printf("Error: negative modulo not supported\n");
			return (-1);
		}
		left->num = left->num % right->num;
		delete_nodes(middle, 2, -1);
		return (2);
	}

	if (right->element_type == INTEGER) {
		right->element_type = FLOAT;
		right->real = (double)right->num;
	}
	if (left->element_type == INTEGER) {
		left->element_type = FLOAT;
		left->real = (double)left->num;
	}

	if (left->real < 0 || right->real < 0) {
		printf("Error: negative modulo not supported\n");
		return (-1);
	}
	int division = (int)(left->real / right->real);
	left->real = left->real - division * right->real;
	delete_nodes(middle, 2, -1);
	return (2);
}
