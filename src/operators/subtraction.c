#include "computer.h"

static int sub_variables(formula_node_t *left,
		formula_node_t *middle, formula_node_t *right)
{
	unknown_var_t *left_var = &left->variable;
	unknown_var_t *right_var = &right->variable;

	if (left_var->degree != right_var->degree)
		return (0);

	if (!left_var->coef_is_double && !right_var->coef_is_double) {
		left_var->int_coef -= right_var->int_coef;
		delete_nodes(middle, 2, -1);
		return (2);
	}
	if (!left_var->coef_is_double) {
		left_var->coef_is_double = 1;
		left_var->double_coef = (double)left_var->int_coef;
	}

	if (right_var->coef_is_double)
		left_var->double_coef -= right_var->double_coef;
	else
		left_var->double_coef -= right_var->int_coef;

	delete_nodes(middle, 2, -1);
	return (2);
}

int	compute_subtraction(formula_node_t *middle)
{
	formula_node_t *left = &middle[-1];
	formula_node_t *right = &middle[1];

	if (right->element_type == VARIABLE && left->element_type == VARIABLE)
		return (sub_variables(left, middle, right));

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
