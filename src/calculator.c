#include "computer.h"

static int integrate_sub_formula(formula_node_t *sub_formula, formula_node_t *formula)
{
	poly_result_t *result = solve_formula(sub_formula);

	if (!result)
		return (-1);

	if (result->nb_solution != 1) {
		printf("Error: parenthesis didn't returned %d results instead of one\n", result->nb_solution);
		return (-1);
	}

	int added_len = join_nodes(formula, result->response);
	free(result->response);
	free(result);
	return (added_len);
}

static int develop_variables(formula_node_t *formula, int *og_size)
{
	int i = -1;

	while (++i < *og_size) {
		if (formula[i].element_type == KNOWN_VAR) {
			formula_node_t *to_add = formula[i].known_var->value;
			delete_nodes(formula + i, 1, -1);
			int added_len = join_nodes(formula + i, to_add);
			if (added_len == -1)
				return (1);
			*og_size += added_len - 1;
		}
	}
	return (0);
}

static int develop_parenthesis(formula_node_t *formula, int *og_size)
{
	int i = -1;

	while (++i < *og_size) {
		if (formula[i].element_type != PARENTHESIS)
			continue ;

		int paren_len = get_parenthesis_len(formula + i);
		formula_node_t *sub_formula = malloc(sizeof(formula_node_t) * paren_len--);
		for (int form = 0; form < paren_len; form++)
			sub_formula[form] = formula[i + form + 1];
		sub_formula[paren_len].element_type = 0;
		delete_nodes(formula + i, paren_len + 2, -1);
		int received_len = integrate_sub_formula(sub_formula, formula + i);
		if (received_len == -1)
			return (1);
		i += received_len;
		*og_size += received_len - (paren_len + 2);
		free(sub_formula);
	}
	return (0);
}

static int develop_exponents(formula_node_t *formula, int *og_size)
{
	int i = -1;

	while (++i < *og_size) {
		if (formula[i].element_type == OPERATOR && formula[i].symbol == '^') {
			int res = compute_power(formula + i);
			if (res == -1)
				return (1);

			*og_size -= res;
			if (res)
				--i;
		}
	}
	return (0);
}

static int develop_mult_and_div(formula_node_t *formula, int *og_size)
{
	int i = -1;
	int res;

	while (++i < *og_size) {
		if (formula[i].element_type == OPERATOR) {
			res = 0;
			if (formula[i].symbol == '*')
				res = compute_multiplication(formula + i);
			else if (formula[i].symbol == '/')
				res = compute_division(formula + i);
			else if (formula[i].symbol == '%')
				res = compute_modulo(formula + i);
			else
				continue ;

			if (res == -1)
				return (1);
			*og_size -= res;
			if (res)
				--i;
		}
	}
	return (0);
}

static int develop_add_and_sub(formula_node_t *formula, int *og_size)
{
	int i = -1;
	int res;

	while (++i < *og_size) {
		if (formula[i].element_type == OPERATOR) {
			res = 0;
			if (formula[i].symbol == '+')
				res = compute_addition(formula + i);
			else if (formula[i].symbol == '-')
				res = compute_subtraction(formula + i);
			else
				continue ;

			if (res == -1)
				return (1);
			*og_size -= res;
			if (res)
				--i;
		}
	}
	return (0);
}

int compute_formula(formula_node_t *formula)
{
	int size = 0;
	
	while (formula[size].element_type)
		size++;

	while (1) {
		int old_size = size;
		if (develop_variables(formula, &size))
			return (1);
		if (develop_parenthesis(formula, &size))
			return (1);
		if (develop_exponents(formula, &size))
			return (1);
		if (develop_mult_and_div(formula, &size))
			return (1);
		if (develop_add_and_sub(formula, &size))
			return (1);
		if (size == old_size)
			break ;
	}
	return (0);
}
