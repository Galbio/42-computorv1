#include "computer.h"

static void solve_delta_zero(unknown_var_t *poly, poly_result_t *dest, int double_coef)
{
	double solution = -(poly[1].double_coef / (2 * poly[2].double_coef));

	dest->nb_solution = 1;
	formula_node_t *sol_nodes = malloc(sizeof(formula_node_t) * 2);

	if (!double_coef && !(poly[1].int_coef % (2 * poly[2].int_coef))) {
		sol_nodes[0].element_type = INTEGER;
		sol_nodes[0].num = (int)solution;
	}
	else {
		sol_nodes[0].element_type = FLOAT;
		sol_nodes[0].real = solution;
	}
	sol_nodes[1].element_type = 0;
	dest->response = sol_nodes;
}

static void solve_delta_positive(unknown_var_t *poly, poly_result_t *dest, double delta)
{
	dest->nb_solution = 2;
	formula_node_t *sol_nodes = malloc(sizeof(formula_node_t) * 3);

	double square = my_sqrt(delta);
	sol_nodes[0].real = (-poly[1].double_coef + square)/ (2 * poly[2].double_coef);
	sol_nodes[1].real = (-poly[1].double_coef - square)/ (2 * poly[2].double_coef);
	sol_nodes[0].element_type = FLOAT;
	sol_nodes[1].element_type = FLOAT;
	sol_nodes[2].element_type = 0;
	dest->response = sol_nodes;
}

void solve_second_degree_poly(unknown_var_t *poly, poly_result_t *dest, int depth)
{
	int double_coef = (poly[0].coef_is_double || poly[1].coef_is_double || poly[2].coef_is_double);
	double delta = my_fpow(poly[1].double_coef, 2);
	delta -= 4 * (poly[0].double_coef * poly[2].double_coef);

	if (BONUS && !depth) {
		printf("Δ = b^2 - 4ac\nΔ = %g^2 - (4 * %g * %g) = %g\n", poly[1].double_coef, poly[2].double_coef, poly[0].double_coef, delta);
	}
	if (delta == 0.0) {
		solve_delta_zero(poly, dest, double_coef);
		return ;
	}
	else if (delta > 0.0) {
		solve_delta_positive(poly, dest, delta);
		return ;
	}
}
