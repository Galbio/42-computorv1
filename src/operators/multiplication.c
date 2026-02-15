#include "computer.h"

static int mult_variables(formula_node_t *left,
		formula_node_t *middle, formula_node_t *right)
{
	int left_is_var = node_is_var(left);
	int right_is_var = node_is_var(right);
	unknown_var_t *left_var = NULL;

	if (left_is_var)
		left_var = &left->variable;

	if (left_is_var && right_is_var) {
		left_var->degree += right->variable.degree;
		delete_nodes(middle, 2, -1);
		return (2);
	}


	if (!left_is_var) {
		formula_node_t temp = *left;
		*left = *right;
		*right = temp;
		left_var = &left->variable;
	}

	if (!left_var->coef_is_double && right->element_type == INTEGER) {
		left_var->int_coef *= right->num;
		delete_nodes(middle, 2, -1);
		return (2);
	}

	double to_add = 0.0;

	if (!left_var->coef_is_double) {
		left_var->coef_is_double = 1;
		left_var->double_coef = (double)left_var->int_coef;
	}
	if (right->element_type == INTEGER)
		to_add = (double)right->num;
	else
		to_add = right->real;
	left_var->double_coef *= to_add;
	delete_nodes(middle, 2, -1);
	return (2);
}

int	compute_multiplication(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (node_is_var(left) || node_is_var(right)) {
		return (mult_variables(left, middle, right));
	}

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
